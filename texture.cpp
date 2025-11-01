// SimpleTexture.h
#pragma once
#include <graphics.h>
#include <string>
#include "texture.h"

void Texture::load(const std::string& filePath)
{
    try
    {
        if (texture)
        {
            delete texture;
        }

        texture = new IMAGE();
        loadimage(texture, filePath.c_str());
    }
    catch (...)
    {
        throw TextureException("无法加载图片: " + filePath);
    }
}

void Texture::draw(int x, int y)
{
    if (!texture)
    {
        throw TextureException("图片未加载");
    }
    putimage(x, y, texture);
}
