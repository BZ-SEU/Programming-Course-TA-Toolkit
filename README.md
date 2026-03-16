# 助教作业批改自动化工具

本项目旨在辅助助教完成学生作业的批改、分析及反馈工作，实现了从作业解压、人工/AI批改到邮件反馈的全流程自动化。

本项目针对东南大学吴健雄学院“计算思维与程序实践I”课程的作业批改需求设计，也适用于其他类似编程作业的批改场景。

## 环境配置

本项目基于 Python 开发，使用前请确保已安装 Python 3.x 环境。

1. 克隆或下载本项目到本地。
2. 安装项目依赖：

```bash
pip install -r requirements.txt
```

注意：部分功能可能依赖 7-Zip 或 WinRAR（用于 `homework_extract.py` 解压部分特定格式），请确保系统路径中包含了相关工具，或根据报错信息进行配置。

## 工作流程

整个作业批改流程分为以下几个步骤：

1. **下载作业**：
   从“学习通app”或其他教学平台下载学生提交的作业压缩包（通常为一个包含所有学生作业的大压缩包）。

2. **解压作业**：
   使用 `homework_extract.py` 对下载的作业包进行解压和归档。
   ```bash
   python homework_extract.py <作业文件夹名/代号>
   ```

3. **作业批改**：
   
   - **方式一：人工批改**
     使用 `homework_correcting.py` 辅助人工批改。该脚本可以根据名单快速定位并打开学生作业文件，配合 IDE 进行查看。
     ```bash
     python homework_correcting.py <作业代号>
     ```
   
   - **方式二：AI 分析**
     使用 `homework_AI_analyze.py` 对学生代码进行自动化分析，生成分析报告。
     ```bash
     python homework_AI_analyze.py <作业代号>
     ```

4. **编写参考答案 (Solution)**：
   在 `参考答案/` 目录下编写对应作业的 Solution 文档（Markdown 格式），用于反馈给学生。

5. **发送反馈邮件**：
   使用 `homework_mail_sender.py` 批量生成并发送包含批改意见、AI 分析报告及参考答案的邮件给学生。
   ```bash
   python homework_mail_sender.py <作业代号>
   ```

## 文件功能说明

### 核心脚本

*   **`homework_extract.py`**
    *   **功能**：一键解压脚本。支持 `.zip`, `.rar`, `.7z` 等多格式。
    *   **逻辑**：遍历指定目录，识别压缩文件并解压到以学生信息命名的文件夹中，方便后续索引。

*   **`homework_correcting.py`**
    *   **功能**：人工批改辅助工具。
    *   **逻辑**：读取学生名单（Excel），遍历已解压的作业文件夹。它可以自动查找学生提交的代码文件（如 cpp, py 等），并调用系统默认编辑器打开，同时可能支持运行简单的测试或检查。

*   **`homework_AI_analyze.py`**
    *   **功能**：利用 AI 接口分析学生代码。
    *   **逻辑**：读取学生代码文件，将其内容发送给 AI 模型（需配置 API Key 或本地模型），获取代码评价、错误分析及改进建议，并生成 Word (`.docx`) 或 Markdown 格式的分析报告（存放于 `AI分析报告/` 目录）。

*   **`homework_mail_sender.py`**
    *   **功能**：批量邮件发送工具。
    *   **逻辑**：
        *   读取学生名单及邮箱地址。
        *   读取对应的 AI 分析报告（如有）和参考答案。
        *   使用 Jinja2 模板 (`email_template.jinja`) 生成个性化邮件内容。
        *   支持生成代码差异对比（Diff），直观展示学生代码与参考答案的区别。
        *   通过 SMTP 服务批量发送邮件。

### 辅助模块 (`mail/`)

*   **`mail/emailer.py`**：处理 SMTP 邮件服务器连接及配置（基于 Pydantic Settings）。
*   **`mail/differ.py`**：文件对比逻辑，基于 `difflib` 实现代码差异的高亮和提取。
*   **`mail/mail.py`**：邮件发送的高级封装，集成 `premailer` 将 CSS 内联化，确保邮件样式在不同客户端的兼容性。
*   **`mail/tinter.py`**：负责邮件内容中代码块的语法高亮或 Diff 颜色渲染。

### 配置文件与模板

*   **`requirements.txt`**：Python 项目依赖列表。
*   **`mail_template.jinja` / `email_template.jinja`**：邮件内容的 HTML 模板，支持动态插入学生名字、作业反馈及分数等信息。

## 目录结构说明

*   `参考答案/`：存放各次作业的参考答案 Markdown 文件。
*   `批改文件/`：存放解压后的学生作业源文件。
*   `批改要点/`：存放助教批改时的评分标准或记录（通常由老师提供）。
*   `AI分析报告/`：由 `homework_AI_analyze.py` 生成的报告文件。
*   `cpp_files/`：用于存放一些临时的 C++ 编译或测试文件。

## 注意事项

*   请确保在 `mail` 模块相关的配置中或者环境变量中正确设置了发件人邮箱的 SMTP 授权码。
*   发送大量邮件时，建议设置适当的延时（脚本中可能已包含 `sleep`），避免触发邮件服务器的流控限制。
