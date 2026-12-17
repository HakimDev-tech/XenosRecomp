#pragma once

#include <cstdint>
#include <string>
#include <vector>

#ifdef _WIN32
#include <d3dcompiler.h>
#endif

struct DxcCompiler
{
    IDxcCompiler3* dxcCompiler = nullptr;

    DxcCompiler();
    ~DxcCompiler();

    IDxcBlob* compile(const std::string& shaderSource, bool compilePixelShader, bool compileLibrary, bool compileSpirv);
#ifdef _WIN32
    std::vector<uint8_t> compileDxbc(const std::string& shaderSource, bool compilePixelShader, uint32_t specConstantsMask, uint64_t shaderHash);
#endif
};
