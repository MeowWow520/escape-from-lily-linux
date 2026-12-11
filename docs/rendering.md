# 渲染分工

本项目同时使用 SDL3 Renderer、SDL3_ttf 和 NanoVG GL3。下表是新增功能应遵循的分工；现有实现与规范不一致的地方列在文末，不应将现状误当成约定。

## 基本职责

| 内容 | 负责方 | 示例 |
| --- | --- | --- |
| 窗口、输入、音频、OpenGL 上下文、最终呈现 | SDL3 | `GameCtx`、`GameManager` |
| 背景、角色、照片、精灵和普通图片 | SDL3 Renderer | `SDL_Texture`、`Image::Render()` |
| 按钮、面板、边框、进度条等 UI 形状 | NanoVG | 路径、圆角、描边、渐变和裁剪 |
| 按钮文字、菜单文字、独立文字实体 | SDL3_ttf 生成文字像素，NanoVG 绘制生成的图像 | `Text::RebuildImage()` 与 `Text::Render()` 的方式 |

SDL3_ttf 负责将字形变成像素，不负责决定文字出现在 SDL 图片层还是 NanoVG UI 层。本规范让文字与 UI 形状一起在 NanoVG 层显示，避免先绘制的 SDL 文字被后绘制的按钮盖住。文字改变时，重新生成文字图像；每帧只绘制已经生成的图像。

## 特效与复杂图形

| 内容 | 负责方 | 判断依据 |
| --- | --- | --- |
| 爆炸序列、烟雾贴图、落叶、角色残影 | SDL3 Renderer | 主要工作是绘制和变换图片 |
| 大量简单粒子 | SDL3 Renderer | 可批量绘制贴图或三角形；少量曲线粒子可用 NanoVG |
| 波纹、圆环、光线轨迹、手绘曲线 | NanoVG | 主要工作是路径和描边 |
| 按钮高亮、进度条动画、面板阴影 | NanoVG | 效果属于 UI 形状 |
| 不规则矢量图案、局部渐变或裁剪 | NanoVG | 主要工作是路径、渐变和裁剪 |
| 单个对象淡入淡出 | 绘制该对象的库 | 调整该对象的透明度，保持原有层级 |
| 相机抖动、对象移动 | 游戏逻辑计算坐标 | 该对象仍由原来的库绘制 |
| 整屏模糊、像素化、色彩滤镜、画面扭曲 | 独立的后处理阶段 | 需要处理 SDL 与 NanoVG 合成后的整张画面；实现前单独设计渲染目标和着色器 |

新效果若同时包含贴图和矢量内容，应拆成所属阶段的两个绘制部分。不要为一个局部效果随意切换整个场景的渲染器。

## 阶段与层级

当前 `GameManager::Render()` 的调用顺序是：

1. `SDL_RenderClear()` 清屏，`Scene::RenderSDL()` 绘制 SDL 图片。
2. `SDL_FlushRenderer()` 提交 SDL 绘制命令。
3. `nvgBeginFrame()` 开始 NanoVG 阶段，`Scene::Render()` 绘制矢量 UI 和文字图像，`nvgEndFrame()` 结束。
4. `SDL_RenderPresent()` 呈现窗口。

因此 SDL 图片默认位于 NanoVG UI 下方。新增 SDL 对象放入 `RenderSDL()`；新增 NanoVG 对象放入 `Render()`。同一阶段的前后顺序由实体绘制顺序决定。若需要一张 SDL 图片覆盖在 NanoVG UI 上方，不能只改实体顺序；先设计明确的额外绘制阶段。

`GameManager` 在 NanoVG 阶段应用逻辑画面的缩放、居中和裁剪。`EntityGame.position.x/y` 用于显示，`z/w` 保存游戏世界坐标；相机换算应在绘制前完成。输入命中测试也必须使用与绘制一致的坐标系。

SDL Renderer 和 NanoVG GL3 共享窗口的图形上下文。跨阶段切换时应保持现有的 `SDL_FlushRenderer()` 边界，不要在 NanoVG 帧中直接调用 `SDL_RenderTexture()`，也不要在 SDL 图片阶段调用 NanoVG 绘图函数。当前混用的 OpenGL 状态和缓冲交换行为仍需在实际窗口中验证；编译成功不能证明层级与显示在所有环境中正常。

## 当前实现与规范的差异

- `Text` 已使用 SDL3_ttf 生成像素，再由 NanoVG 显示。
- `Button::DrawButtonText()` 目前直接调用 NanoVG 的字体和文字接口。按本规范，它后续应改为 SDL3_ttf 生成文字图像，再交给 NanoVG 绘制；本文件只规定分工，没有修改这段实现。
- 当前项目尚无整屏后处理阶段。新增模糊或像素化效果前，先确定两层如何合成到同一个渲染目标。

运行时图片和字体放在被 Git 忽略的 `assets/`。新增资源时，应记录获取方式和相对路径。
