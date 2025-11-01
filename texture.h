#pragma once
// txException.h
#pragma once
#include <exception>
#include <string>
//透明贴图函数


class TextureException : public std::exception 
{
private:
    std::string message;

public:
    TextureException(const std::string& msg) : message(msg) {}

    const char* what() const noexcept override 
    {
        return message.c_str();
    }
};

class Texture
{
private:
    IMAGE* texture;

public:
    // 构造函数
    Texture() : texture(nullptr) {}

    // 析构函数
    ~Texture() 
    {
        if (texture)
        {
            delete texture;
            texture = nullptr;
        }
    }

    // 加载图片
    void load(const std::string& filePath);

    // 在指定位置贴图
    void draw(int x, int y);

    // 检查是否已加载
    bool isLoaded() const
    {
        return texture != nullptr;
    }

    // 获取图片尺寸
    int getWidth() const
    {
        if (!texture) return 0;
        return texture->getwidth();
    }

    int getHeight() const
    {
        if (!texture) return 0;
        return texture->getheight();
    }
};