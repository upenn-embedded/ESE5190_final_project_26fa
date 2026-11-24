# 手势控制机器人网站模板

首页结构参考 Amazing Alarmo，页面代码与示意图为重新编写。原站图片、视频和团队文字未复制。

## 预览

直接双击 `docs/index.html` 即可打开网站，无需安装依赖。

也可在本目录运行 `python3 -m http.server 8080 --directory docs`，打开 http://localhost:8080。

## 自己修改

- 配色：修改 `docs/style.css` 顶部 `:root` 中的 `--orange-start`、`--orange-end`、`--accent`。
- 文字：用 VS Code 打开对应 HTML 文件，修改标签之间的文字。页面顶部团队信息目前需要在四个 HTML 文件中分别修改。
- 图片：把图片放进 `docs/assets/`，将首页 `img` 的 `src` 改为 `assets/你的文件名.jpg`，并更新 `alt` 和图注。
- 视频：在首页 Demonstration Video 区域，用 `<video controls src="assets/demo.mp4"></video>` 替换占位框；也可以使用 YouTube 的嵌入代码。
- 系统图：修改 `system.html`，或插入你自己的系统框图。
- 软件、硬件需求：分别修改 `software.html`、`hardware.html`。
- 交互：修改 `demo.js` 的速度或按键。此演示仅在浏览器中模拟，不会控制硬件。

## 文件

`docs/` 是完整静态网站，可单独复制和部署。当前内容是可编辑草稿，实测结果未填写，团队姓名和视频待替换。

## GitHub Pages

在仓库 Settings → Pages 中选择 Deploy from a branch，分支 main，目录 /docs，保存。预期地址：https://upenn-embedded.github.io/ESE5190_final_project_26fa/ 。
