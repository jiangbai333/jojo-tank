#pragma once

// 抽象基类 Render
class Render {
public:
    // 纯虚函数：必须由子类实现
    virtual void render() = 0;             // 初始化
    virtual void clear() = 0;            // 清屏
    virtual void draw(const std::string& obj) = 0; // 绘制
    virtual void present() = 0;          // 显示渲染结果
};