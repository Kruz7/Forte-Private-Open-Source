#pragma once
#include <d3d11.h>

bool LoadLogoTexture(ID3D11Device* device, ID3D11ShaderResourceView** outTexture);
bool LoadLogoTextureFromBytes(ID3D11Device* device, const unsigned char* imageData, size_t imageSize, ID3D11ShaderResourceView** outTexture);
