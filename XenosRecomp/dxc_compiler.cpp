#include "dxc_compiler.h"

#include <regex>

DxcCompiler::DxcCompiler()
{
    HRESULT hr = DxcCreateInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&dxcCompiler));
    assert(SUCCEEDED(hr));
}

DxcCompiler::~DxcCompiler()
{
    dxcCompiler->Release();
}

IDxcBlob* DxcCompiler::compile(const std::string& shaderSource, bool compilePixelShader, bool compileLibrary, bool compileSpirv)
{
    DxcBuffer source{};
    source.Ptr = shaderSource.c_str();
    source.Size = shaderSource.size();

    const wchar_t* args[32]{};
    uint32_t argCount = 0;

    const wchar_t* target = nullptr;
    if (compileLibrary)
    {
        assert(!compileSpirv);
        target = L"-T lib_6_3";
    }
    else
    {
        if (compilePixelShader)
            target = L"-T ps_6_0";
        else
            target = L"-T vs_6_0";
    }

    args[argCount++] = target;
    args[argCount++] = L"-HV 2021";
    args[argCount++] = L"-all-resources-bound";

    if (compileSpirv)
    {
        args[argCount++] = L"-spirv";
        args[argCount++] = L"-fvk-use-dx-layout";

        if (!compilePixelShader)
            args[argCount++] = L"-fvk-invert-y";
    }
    else
    {
        args[argCount++] = L"-Wno-ignored-attributes";
        args[argCount++] = L"-Qstrip_reflect";
    }

    args[argCount++] = L"-Qstrip_debug";

#ifdef UNLEASHED_RECOMP
    args[argCount++] = L"-DUNLEASHED_RECOMP";
#endif

    IDxcResult* result = nullptr;
    HRESULT hr = dxcCompiler->Compile(&source, args, argCount, nullptr, IID_PPV_ARGS(&result));

    IDxcBlob* object = nullptr;
    if (SUCCEEDED(hr))
    {
        assert(result != nullptr);

        HRESULT status;
        hr = result->GetStatus(&status);
        assert(SUCCEEDED(hr));

        if (FAILED(status))
        {
            if (result->HasOutput(DXC_OUT_ERRORS))
            {
                IDxcBlobUtf8* errors = nullptr;
                hr = result->GetOutput(DXC_OUT_ERRORS, IID_PPV_ARGS(&errors), nullptr);
                assert(SUCCEEDED(hr) && errors != nullptr);

                fputs(errors->GetStringPointer(), stderr);

                errors->Release();
            }
        }
        else
        {
            hr = result->GetOutput(DXC_OUT_OBJECT, IID_PPV_ARGS(&object), nullptr);
            assert(SUCCEEDED(hr) && object != nullptr);
        }

        result->Release();
    }
    else
    {
        assert(result == nullptr);
    }

    return object;
}

#ifdef _WIN32
std::vector<uint8_t> DxcCompiler::compileDxbc(
    const std::string& shaderSource, bool compilePixelShader, uint32_t specConstantsMask, uint64_t shaderHash)
{
    // Convert the generated DXIL/Vulkan-oriented HLSL resource declarations to
    // a single D3D11 register namespace. Texture dimensions use disjoint ranges.
    std::string sm5Source = shaderSource;
    // Vulkan location/binding attributes are not part of the SM5 HLSL
    // grammar; XenosRecomp already emits the corresponding semantics.
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(\[\s*\[\s*vk::[A-Za-z_][A-Za-z0-9_]*\s*(\(\s*[^)]*\s*\))?\s*\]\s*\]\s*)"), "");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(register\s*\(\s*t0\s*,\s*space0\s*\))"), "register(t0)");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(register\s*\(\s*t0\s*,\s*space1\s*\))"), "register(t16)");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(register\s*\(\s*t0\s*,\s*space2\s*\))"), "register(t32)");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(register\s*\(\s*s0\s*,\s*space3\s*\))"), "register(s0)");
    sm5Source = std::regex_replace(sm5Source, std::regex(R"(,\s*space4\b)"), "");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_Texture2DDescriptorHeap\s*\[\s*\])"), "g_Texture2DDescriptorHeap[16]");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_Texture3DDescriptorHeap\s*\[\s*\])"), "g_Texture3DDescriptorHeap[16]");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_TextureCubeDescriptorHeap\s*\[\s*\])"), "g_TextureCubeDescriptorHeap[16]");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_SamplerDescriptorHeap\s*\[\s*\])"), "g_SamplerDescriptorHeap[16]");
    // SharedConstants is rewritten by Plume so each sN index equals its
    // physical D3D11 sampler slot. Use literal slots wherever generated code
    // addresses those fields directly; FXC rejects dynamic sampler indexing.
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_SamplerDescriptorHeap\s*\[\s*s(\d+)_SamplerDescriptorIndex\s*\])"),
        "g_SamplerDescriptorHeap[$1]");
    // SharedConstants is rewritten by Plume so each guest texture descriptor
    // field equals its physical D3D11 slot; use literal resource indices when
    // generated shader bodies address those fields directly.
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_Texture2DDescriptorHeap\s*\[\s*s(\d+)_Texture2DDescriptorIndex\s*\])"),
        "g_Texture2DDescriptorHeap[$1]");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_Texture3DDescriptorHeap\s*\[\s*s(\d+)_Texture3DDescriptorIndex\s*\])"),
        "g_Texture3DDescriptorHeap[$1]");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(g_TextureCubeDescriptorHeap\s*\[\s*s(\d+)_TextureCubeDescriptorIndex\s*\])"),
        "g_TextureCubeDescriptorHeap[$1]");
    // Lower every declared SharedConstants descriptor field using the
    // register/slot layout shared with Plume's D3D11 remapper.
    struct DescriptorFieldBinding {
        std::string field;
        std::string heap;
        uint32_t slot;
    };
    std::vector<DescriptorFieldBinding> descriptorBindings;
    const std::regex descriptorFieldPattern(
        R"(uint\s+([A-Za-z_][A-Za-z0-9_]*_(Texture2D|Texture3D|TextureCube|Sampler)DescriptorIndex)\s*:\s*packoffset\s*\(\s*c([0-9]+)\s*\.\s*([xyzw])\s*\)\s*;)");
    for (std::sregex_iterator it(sm5Source.begin(), sm5Source.end(),
             descriptorFieldPattern), end; it != end; ++it) {
        const std::string field = (*it)[1].str();
        const std::string type = (*it)[2].str();
        const uint32_t registerIndex = static_cast<uint32_t>(
            std::stoul((*it)[3].str()));
        const std::string component = (*it)[4].str();
        const uint32_t baseRegister = type == "Texture2D" ? 0u :
            type == "Texture3D" ? 4u :
            type == "TextureCube" ? 8u : 12u;
        if (registerIndex < baseRegister || registerIndex >= baseRegister + 4u)
            continue;
        const uint32_t componentIndex = component == "x" ? 0u :
            component == "y" ? 1u : component == "z" ? 2u : 3u;
        const uint32_t slot = (registerIndex - baseRegister) * 4u +
            componentIndex;
        if (slot >= 16u) continue;
        const std::string heap = type == "Texture2D"
            ? "g_Texture2DDescriptorHeap" :
            type == "Texture3D" ? "g_Texture3DDescriptorHeap" :
            type == "TextureCube" ? "g_TextureCubeDescriptorHeap" :
            "g_SamplerDescriptorHeap";
        descriptorBindings.push_back({ field, heap, slot });
    }
    for (const auto &binding : descriptorBindings) {
        const std::regex accessPattern(binding.heap +
            R"(\s*\[\s*)" + binding.field + R"(\s*\])");
        sm5Source = std::regex_replace(sm5Source, accessPattern,
            binding.heap + "[" + std::to_string(binding.slot) + "]");
    }
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(1ull\s*<<\s*semanticIndex)"), "1u << semanticIndex");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(1ul\s*l\s*<<\s*semanticIndex)"), "1u << semanticIndex");
    // D3DPreprocess may emit the multiline empty-argument macro without
    // preserving its continuation slashes. Rebuild it as a single-line
    // object-like macro so the declarations remain inside the cbuffer.
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(#\s*define\s+DEFINE_SHARED_CONSTANTS\s*\(\s*\)[\s\S]*?float\s+g_AlphaThreshold\s*:\s*packoffset\s*\(\s*c17\.x\s*\)\s*;)"),
        "#define DEFINE_SHARED_CONSTANTS uint g_Booleans : packoffset(c16.x); uint g_SwappedTexcoords : packoffset(c16.y); float2 g_HalfPixelOffset : packoffset(c16.z); float g_AlphaThreshold : packoffset(c17.x);");
    sm5Source = std::regex_replace(sm5Source,
        std::regex(R"(\bDEFINE_SHARED_CONSTANTS\s*\(\s*\))"),
        "DEFINE_SHARED_CONSTANTS");

    // HLSL select() is not part of the SM5 FXC language surface. Supply the
    // small overload set used by the generated shader templates.
    const char* selectHelpers =
        "float select(bool c, float a, float b) { return c ? a : b; }\n"
        "float2 select(bool c, float2 a, float2 b) { return c ? a : b; }\n"
        "float3 select(bool c, float3 a, float3 b) { return c ? a : b; }\n"
        "float4 select(bool c, float4 a, float4 b) { return c ? a : b; }\n"
        "float2 select(bool2 c, float2 a, float2 b) { return float2(c.x ? a.x : b.x, c.y ? a.y : b.y); }\n"
        "float3 select(bool3 c, float3 a, float3 b) { return float3(c.x ? a.x : b.x, c.y ? a.y : b.y, c.z ? a.z : b.z); }\n"
        "float4 select(bool4 c, float4 a, float4 b) { return float4(c.x ? a.x : b.x, c.y ? a.y : b.y, c.z ? a.z : b.z, c.w ? a.w : b.w); }\n";
    sm5Source.insert(0, selectHelpers);

    ID3DBlob* bytecode = nullptr;
    ID3DBlob* diagnostics = nullptr;
    const char* target = compilePixelShader ? "ps_5_0" : "vs_5_0";
    const UINT flags = D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3;

    const std::string specConstantsValue = std::to_string(specConstantsMask);
    const D3D_SHADER_MACRO dxbcMacros[] = {
        { "XENOS_RECOMP_DXBC", "1" },
        { "UNLEASHED_RECOMP", "1" },
        { "XENOS_RECOMP_SPEC_CONSTANTS", specConstantsValue.c_str() },
        { nullptr, nullptr }
    };

    // Capture the exact preprocessed translation unit seen by FXC. The raw
    // generated source still contains both DXBC and non-DXBC #ifdef branches,
    // so it cannot establish which sampler-indexing path was selected.
    ID3DBlob* preprocessedSource = nullptr;
    ID3DBlob* preprocessDiagnostics = nullptr;
    const HRESULT preprocessHr = D3DPreprocess(
        sm5Source.data(), sm5Source.size(),
        "XenosRecomp-generated-sm5.hlsl", dxbcMacros, nullptr,
        &preprocessedSource, &preprocessDiagnostics);
    if (preprocessDiagnostics) {
        const char* message = static_cast<const char*>(preprocessDiagnostics->GetBufferPointer());
        if (message && preprocessDiagnostics->GetBufferSize())
            fputs(message, FAILED(preprocessHr) ? stderr : stdout);
        preprocessDiagnostics->Release();
    }
    if (FAILED(preprocessHr) || !preprocessedSource) {
        fmt::print(stderr, "D3DPreprocess failed before DXBC compilation (HRESULT 0x{:08X})\\n",
            static_cast<uint32_t>(preprocessHr));
    }

    const HRESULT hr = D3DCompile(
        sm5Source.data(), sm5Source.size(),
        "XenosRecomp-generated-sm5.hlsl", dxbcMacros, nullptr, "main", target,
        flags, 0, &bytecode, &diagnostics);

    if (diagnostics) {
        const char* message = static_cast<const char*>(diagnostics->GetBufferPointer());
        if (message && diagnostics->GetBufferSize())
            fputs(message, FAILED(hr) ? stderr : stdout);
        diagnostics->Release();
    }

    if (FAILED(hr) || !bytecode) {
        const char* dumpPrefix = std::getenv("XENOS_RECOMP_DUMP_DXBC_PREPROCESSED_HLSL");
        if (preprocessedSource && dumpPrefix && *dumpPrefix) {
            const std::string dumpPath = fmt::format("{}-{:016X}.hlsl", dumpPrefix, shaderHash);
            FILE* dumpFile = fopen(dumpPath.c_str(), "wb");
            if (dumpFile) {
                fwrite(preprocessedSource->GetBufferPointer(), 1,
                    preprocessedSource->GetBufferSize(), dumpFile);
                fclose(dumpFile);
                fmt::print(stderr, "Failed DXBC preprocessed shader 0x{:016X} written to {}\\n",
                    shaderHash, dumpPath);
            }
        }
        if (preprocessedSource) preprocessedSource->Release();
        if (bytecode) bytecode->Release();
        return {};
    }
    if (preprocessedSource) preprocessedSource->Release();

    const auto* begin = static_cast<const uint8_t*>(bytecode->GetBufferPointer());
    std::vector<uint8_t> result(begin, begin + bytecode->GetBufferSize());
    bytecode->Release();
    return result;
}
#endif
