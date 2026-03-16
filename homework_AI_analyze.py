#!/usr/bin/env python3
#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
AI 作业分析脚本（安全版）

整体功能：
- 批量读取学生提交的源码文件（如 C++/Python），按学生和作业组织内容。
- 将学生代码与作业要求一起发送给后端 AI 接口，获取自动分析结果（正确性、规范性、改进建议等）。
- 为每位学生生成独立的分析报告（docx/Markdown），统一保存在 “AI分析报告/” 目录下，供助教参考或直接发给学生。

使用方法：
    python homework_AI_analyze.py Proj01

其中：
- Proj01 为作业代号，需与“批改文件/”“学生提交作业/”中的对应目录一致。
- 运行前请配置好访问 AI 服务所需的 API Key / 服务器地址等参数（在脚本中或环境变量中）。
"""

import pandas as pd
import zipfile
import os
import sys
import requests
import json
from pathlib import Path
from docx import Document
import datetime


def read_student_info(excel_path):
    try:
        df = pd.read_excel(excel_path)
        if len(df.columns) >= 3:
            df.columns = ['学号', '姓名', '邮箱'] + list(df.columns[3:])
        else:
            raise ValueError("Excel文件列数不足，至少需要3列（学号、姓名、邮箱）")
        df = df.dropna(subset=['学号', '姓名'])
        print(f"成功读取学生信息，共 {len(df)} 名学生")
        return df
    except Exception as e:
        print(f"读取Excel文件失败: {e}")
        return None


def read_homework_requirements(docx_path):
    try:
        if not os.path.exists(docx_path):
            print(f"作业题目文件不存在: {docx_path}")
            return None
        doc = Document(docx_path)
        content = []
        for paragraph in doc.paragraphs:
            if paragraph.text.strip():
                content.append(paragraph.text.strip())
        homework_text = '\n'.join(content)
        print(f"成功读取作业题目，共 {len(homework_text)} 字符")
        return homework_text
    except Exception as e:
        print(f"读取作业题目失败: {e}")
        return None


def call_ollama_api(prompt, model="gpt-oss:20b"):
    try:
        url = "http://localhost:11434/api/generate"
        data = {"model": model, "prompt": prompt, "stream": False}
        print(f"正在调用AI模型分析... (模型: {model})")
        response = requests.post(url, json=data, timeout=1200)
        if response.status_code == 200:
            result = response.json()
            return result.get('response', '')
        else:
            print(f"AI API调用失败: {response.status_code}")
            return None
    except requests.exceptions.ConnectionError:
        print("错误: 无法连接到ollama服务，请确保ollama正在运行")
        return None
    except requests.exceptions.Timeout:
        print("错误: AI响应超时")
        return None
    except Exception as e:
        print(f"AI API调用失败: {e}")
        return None


def analyze_homework_requirements(homework_text):
    if not homework_text:
        return None
    analysis_prompt = f"""
请分析以下C++作业题目，并给出详细的分析和建议。如果有多道题目，请依次分别分析每道题：

作业题目：
{homework_text}

请按照以下格式回答：

## 作业要求分析
- 如果有多道题目，请为每道题分别编号分析
- 简要概括每道题的主要要求
- 分析需要实现的核心功能
- 识别关键的技术点和难点

## 评分要点
- 列出应该关注的主要评分标准
- 包括代码质量、功能完整性、算法效率等方面
- 如果有多道题，请分别说明每道题的评分重点

## 测试建议
- 提供具体的测试用例建议
- 包括正常情况和边界情况的测试
- 建议的输入输出示例
- 如果有多道题，请为每道题分别提供测试建议

## 常见问题预测
- 预测学生可能遇到的常见问题
- 提供相应的解决思路

请用中文回答，内容要详细且实用。
"""
    import time
    start_time = time.time()
    print(f"正在分析作业要求...")
    result = call_ollama_api(analysis_prompt)
    end_time = time.time()
    analysis_time = (end_time - start_time) / 60
    print(f"✅ 作业要求分析完成，用时 {analysis_time:.1f} 分钟")
    return result


def _safe_format_template(tpl: str) -> str:
    """将任意文本的花括号整体转义，再恢复我们需要的四个占位符。"""
    if tpl is None:
        return None
    safe = tpl.replace('{', '{{').replace('}', '}}')
    for key in ('student_name', 'student_id', 'homework_requirements', 'student_code'):
        safe = safe.replace('{{' + key + '}}', '{' + key + '}')
    return safe


def generate_student_analysis_prompt(homework_text, requirements_analysis):
    if not homework_text:
        return None
    prompt_generation_prompt = f"""
基于以下作业题目和分析结果，请生成一个用于分析学生C++代码的详细prompt模板：

原始作业题目：
{homework_text}

作业分析结果：
{requirements_analysis if requirements_analysis else "无分析结果"}

请生成一个学生代码分析prompt，要求：
1. 包含对每道题目的具体要求和检查点
2. 明确指出需要验证的功能点
3. 包含详细的评分标准
4. 涵盖常见错误检查点
5. 适用于自动化代码分析
6. 当前学生为c++代码初学者，请不要提出过于复杂的要求

生成的prompt应该直接可用，无需额外格式化。请直接输出完整的prompt内容，不要添加其他说明文字。
"""
    import time
    start_time = time.time()
    print(f"正在生成学生代码分析prompt模板...")
    prompt_template = call_ollama_api(prompt_generation_prompt)
    end_time = time.time()
    generation_time = (end_time - start_time) / 60
    print(f"✅ 学生代码分析prompt生成完成，用时 {generation_time:.1f} 分钟")
    if prompt_template:
        safe_prompt_template = _safe_format_template(prompt_template)
        student_prompt = (
            "请分析以下学生的C++作业代码：\n\n"
            "学生信息：{student_name} (学号: {student_id})\n\n"
            "作业要求：\n{homework_requirements}\n\n"
            "学生代码：\n{student_code}\n\n"
            + safe_prompt_template +
            "\n\n请按照以下格式进行详细分析：\n\n"
            "## 功能完整性分析\n"
            "- 逐一检查每道题目的完成情况\n"
            "- 列出已实现的功能\n"
            "- 指出缺失的功能\n\n"
            "## 代码质量评估\n"
            "- 代码结构和组织\n"
            "- 变量命名规范\n"
            "- 注释质量\n"
            "- 编程风格\n\n"
            "## 算法和逻辑分析\n"
            "- 算法正确性\n"
            "- 逻辑清晰度\n"
            "- 效率分析\n\n"
            "## 错误和问题\n"
            "- 语法错误（如果有）\n"
            "- 逻辑错误\n"
            "- 潜在的运行时问题\n\n"
            "## 改进建议\n"
            "- 具体的改进建议\n"
            "- 优化方案\n\n"
            "## 总体评价和建议分数\n"
            "- 给出总体评价\n"
            "- 如果有多道题，请分别给出每道题的分数\n"
            "- 总分（满分100分）\n\n"
            "请用中文回答，分析要详细且专业。注意，当前学生为c++代码初学者，请不要提出过于复杂的要求。\n"
        )
        return student_prompt
    return None


def find_student_homework_files(homework_num, student_id, student_name):
    cpp_files = []
    try:
        parent_folder_path = '学生提交作业'
        folder_start = f'2025-2026秋季-{homework_num}'
        found_folder_path = None
        for entry in os.listdir(parent_folder_path):
            entry_path = os.path.join(parent_folder_path, entry)
            if os.path.isdir(entry_path) and entry.startswith(folder_start):
                found_folder_path = entry_path
                break
        if found_folder_path:
            homework_folder = found_folder_path
        else:
            print(f"    ❌ 作业文件夹不存在: {found_folder_path}")
            print(f"    请先运行: python homework_extract.py {homework_num}")
            return []
        possible_folder_names = [
            f"{student_id}-{student_name}",
            f"{student_id}_{student_name}",
            student_id,
            student_name,
        ]
        student_folder = None
        for folder_name in possible_folder_names:
            folder_path = os.path.join(homework_folder, folder_name)
            if os.path.exists(folder_path) and os.path.isdir(folder_path):
                student_folder = folder_path
                break
        if not student_folder:
            for item in os.listdir(homework_folder):
                item_path = os.path.join(homework_folder, item)
                if os.path.isdir(item_path):
                    if student_id in item or student_name in item:
                        student_folder = item_path
                        break
        if not student_folder:
            print(f"    ❌ 未找到学生文件夹: {student_name}({student_id})")
            return []
        print(f"    📁 找到学生文件夹: {os.path.basename(student_folder)}")
        for root, dirs, files in os.walk(student_folder):
            for file in files:
                if file.lower().endswith(('.cpp', '.h', '.hpp', '.c', '.cc', '.cxx')):
                    file_path = os.path.join(root, file)
                    cpp_files.append(file_path)
        if cpp_files:
            print(f"    📄 找到 {len(cpp_files)} 个C++代码文件")
            for file_path in cpp_files:
                print(f"       - {os.path.relpath(file_path, student_folder)}")
        return cpp_files
    except Exception as e:
        print(f"    ❌ 查找学生作业文件失败: {e}")
        return []


def read_code_file(file_path):
    try:
        encodings = ['utf-8', 'gbk', 'gb2312', 'utf-8-sig']
        for encoding in encodings:
            try:
                with open(file_path, 'r', encoding=encoding) as f:
                    return f.read()
            except UnicodeDecodeError:
                continue
        print(f"警告: 无法读取文件 {file_path}，编码不支持")
        return None
    except Exception as e:
        print(f"读取文件失败 {file_path}: {e}")
        return None


def analyze_student_code(student_name, student_id, cpp_files, homework_requirements, student_prompt_template):
    if not cpp_files:
        return f"**{student_name} ({student_id})**: 未找到C++代码文件"
    code_content = []
    for file_path in cpp_files:
        file_name = os.path.basename(file_path)
        content = read_code_file(file_path)
        if content:
            code_content.append(f"文件: {file_name}\n```cpp\n{content}\n```")
    if not code_content:
        return f"**{student_name} ({student_id})**: 无法读取代码文件内容"
    all_code = '\n\n'.join(code_content)
    if student_prompt_template:
        safe_tpl = _safe_format_template(student_prompt_template)
        prompt = safe_tpl.format(
            student_name=student_name,
            student_id=student_id,
            homework_requirements=homework_requirements[:1000] if homework_requirements else "无作业要求信息",
            student_code=all_code,
        )
    else:
        prompt = f"""
请分析以下学生的C++作业代码：

学生信息：{student_name} (学号: {student_id})

作业要求：
{homework_requirements[:1000] if homework_requirements else "无作业要求信息"}

学生代码：
{all_code}

请按照以下格式进行详细分析：

## 功能完整性分析
- 分析代码是否满足作业要求
- 列出已实现的功能
- 指出缺失的功能

## 代码质量评估
- 代码结构和组织
- 变量命名规范
- 注释质量
- 编程风格

## 算法和逻辑分析
- 算法正确性
- 逻辑清晰度
- 效率分析

## 错误和问题
- 语法错误（如果有）
- 逻辑错误
- 潜在的运行时问题

## 改进建议
- 具体的改进建议
- 优化方案

## 总体评价和建议分数
- 给出总体评价
- 建议分数（满分100分）

请用中文回答，分析要详细且专业。
如果markdown中包含数学公式，请用html格式。
"""
    import time
    start_time = time.time()
    print(f"    正在分析 {student_name} 的代码...")
    result = call_ollama_api(prompt)
    end_time = time.time()
    analysis_time = (end_time - start_time) / 60
    print(f"    ✅ {student_name} 代码分析完成，用时 {analysis_time:.1f} 分钟")
    if result:
        return f"## {student_name} ({student_id})\n\n{result}"
    else:
        return f"**{student_name} ({student_id})**: AI分析失败"


def save_analysis_to_markdown(homework_num, requirements_analysis, student_prompt_template, prompt_generation_time, student_analyses, output_path):
    try:
        current_time = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        content = f"""# {homework_num} 作业AI分析报告

**生成时间**: {current_time}  
**分析模型**: ollama本地部署 (gpt-oss:20b)  
**学生数量**: {len(student_analyses)}

---

# 作业要求分析

{requirements_analysis if requirements_analysis else "无法获取作业要求分析"}

---

# 学生代码分析Prompt模板

**生成用时**: {prompt_generation_time:.1f} 分钟

以下是本次分析中使用的学生代码分析prompt模板：

```
{student_prompt_template if student_prompt_template else "未生成动态prompt模板"}
```

---

# 学生作业分析

"""
        for analysis in student_analyses:
            content += f"{analysis}\n\n---\n\n"
        with open(output_path, 'w', encoding='utf-8') as f:
            f.write(content)
        print(f"分析报告已更新: {output_path}")
    except Exception as e:
        print(f"保存分析报告失败: {e}")


def update_requirements_analysis(homework_num, requirements_analysis, output_path):
    try:
        current_time = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        content = f"""# {homework_num} 作业AI分析报告

**生成时间**: {current_time}  
**分析模型**: ollama本地部署 (gpt-oss:20b)  
**状态**: 正在生成学生代码分析prompt...

---

# 作业要求分析

{requirements_analysis if requirements_analysis else "无法获取作业要求分析"}

---

# 学生代码分析Prompt模板

正在生成中，请稍候...

---

# 学生作业分析

分析进行中，请稍候...

"""
        with open(output_path, 'w', encoding='utf-8') as f:
            f.write(content)
        print(f"✅ 作业要求分析已保存到报告文件")
    except Exception as e:
        print(f"更新作业要求分析失败: {e}")


def update_prompt_template(student_prompt_template, prompt_generation_time, output_path):
    try:
        existing_content = ""
        if os.path.exists(output_path):
            with open(output_path, 'r', encoding='utf-8') as f:
                existing_content = f.read()
        prompt_section = f"""# 学生代码分析Prompt模板

**生成用时**: {prompt_generation_time:.1f} 分钟

以下是本次分析中使用的学生代码分析prompt模板：

```
{student_prompt_template if student_prompt_template else "prompt模板生成失败"}
```"""
        if "# 学生代码分析Prompt模板" in existing_content:
            start_marker = "# 学生代码分析Prompt模板"
            end_marker = "# 学生作业分析"
            start_idx = existing_content.find(start_marker)
            end_idx = existing_content.find(end_marker)
            if start_idx != -1 and end_idx != -1:
                new_content = (existing_content[:start_idx] + prompt_section + "\n\n---\n\n" + existing_content[end_idx:])
            else:
                new_content = existing_content.replace("正在生成中，请稍候...", prompt_section)
        else:
            new_content = existing_content.replace("正在生成中，请稍候...", prompt_section)
        new_content = new_content.replace("**状态**: 正在生成学生代码分析prompt...", "**状态**: 正在分析学生作业...")
        current_time = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        import re
        new_content = re.sub(r'\*\*生成时间\*\*: [^\n]+', f"**生成时间**: {current_time}", new_content)
        with open(output_path, 'w', encoding='utf-8') as f:
            f.write(new_content)
        print(f"✅ prompt模板已保存到报告文件")
    except Exception as e:
        print(f"更新prompt模板失败: {e}")


def append_student_analysis(student_analysis, output_path):
    try:
        existing_content = ""
        if os.path.exists(output_path):
            with open(output_path, 'r', encoding='utf-8') as f:
                existing_content = f.read()
        if "分析进行中，请稍候..." in existing_content:
            new_content = existing_content.replace("分析进行中，请稍候...", f"{student_analysis}\n\n---\n\n")
        else:
            new_content = existing_content.rstrip() + f"\n\n{student_analysis}\n\n---\n\n"
        import re
        count_match = re.search(r'\*\*学生数量\*\*: (\d+)', new_content)
        if count_match:
            current_count = int(count_match.group(1))
            new_count = current_count + 1
            new_content = new_content.replace(f"**学生数量**: {current_count}", f"**学生数量**: {new_count}")
        else:
            student_count = new_content.count("##") - 1
            if student_count < 0:
                student_count = 1
            new_content = new_content.replace("**状态**: 正在分析学生作业...", f"**学生数量**: {student_count}")
        current_time = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        new_content = re.sub(r'\*\*生成时间\*\*: [^\n]+', f"**生成时间**: {current_time}", new_content)
        with open(output_path, 'w', encoding='utf-8') as f:
            f.write(new_content)
        print(f"  📝 学生分析已追加到报告文件")
    except Exception as e:
        print(f"追加学生分析失败: {e}")


def process_homework_ai_analysis(homework_num, students_df, homework_requirements, output_path, student_prompt_template):
    parent_folder_path = '学生提交作业'
    folder_start = f'2025-2026秋季-{homework_num}'
    found_folder_path = None
    for entry in os.listdir(parent_folder_path):
        entry_path = os.path.join(parent_folder_path, entry)
        if os.path.isdir(entry_path) and entry.startswith(folder_start):
            found_folder_path = entry_path
            break
    if found_folder_path:
        homework_folder = found_folder_path
    else:
        print(f"    ❌ 作业文件夹不存在: {found_folder_path}")
        print(f"    请先运行: python homework_extract.py {homework_num}")
        return []
    student_analyses = []
    try:
        print(f"从解压作业文件夹读取学生作业: {homework_folder}")
        for index, student in students_df.iterrows():
            student_id = str(student['学号']).strip()
            student_name = str(student['姓名']).strip()
            print(f"\n正在处理第 {index + 1} 名学生: {student_name} ({student_id})")
            cpp_files = find_student_homework_files(homework_num, student_id, student_name)
            if cpp_files:
                print(f"  找到 {len(cpp_files)} 个C++代码文件")
                analysis = analyze_student_code(student_name, student_id, cpp_files, homework_requirements, student_prompt_template)
                student_analyses.append(analysis)
                append_student_analysis(analysis, output_path)
            else:
                print(f"  ❌ 未找到C++代码文件")
                analysis = f"## {student_name} ({student_id})\n\n**状态**: 未找到C++代码文件"
                student_analyses.append(analysis)
                append_student_analysis(analysis, output_path)
    except Exception as e:
        print(f"处理学生作业时发生错误: {e}")
    return student_analyses


def main():
    print("=== AI作业分析程序（安全版） ===")
    if len(sys.argv) != 2:
        print("使用方法: python homework_AI_analyze_safe.py <作业代号>")
        print("示例: python homework_AI_analyze_safe.py Proj01")
        return
    homework_num = sys.argv[1]
    excel_path = "students.xlsx"
    homework_docx_path = None
    homework_dir = "作业题目"
    if os.path.exists(homework_dir):
        for file in os.listdir(homework_dir):
            if file.startswith(f"{homework_num}_") and file.lower().endswith('.docx'):
                homework_docx_path = os.path.join(homework_dir, file)
                break
    if homework_docx_path is None:
        homework_docx_path = f"作业题目\\{homework_num}_未找到.docx"
    parent_folder_path = '学生提交作业'
    folder_start = f'2025-2026秋季-{homework_num}'
    extract_folder = None
    for entry in os.listdir(parent_folder_path):
        entry_path = os.path.join(parent_folder_path, entry)
        if os.path.isdir(entry_path) and entry.startswith(folder_start):
            extract_folder = entry_path
            break
    output_path = f"AI分析报告\\{homework_num}_AI分析报告.md"
    print(f"作业编号: {homework_num}")
    print(f"学生信息文件: {excel_path}")
    print(f"作业题目文件: {homework_docx_path}")
    print(f"解压作业文件夹: {extract_folder}")
    print(f"输出报告文件: {output_path}")
    if not os.path.exists(excel_path):
        print(f"错误：学生信息文件不存在: {excel_path}")
        return
    if not os.path.exists(extract_folder):
        print(f"错误：解压作业文件夹不存在: {extract_folder}")
        print("请先运行 homework_extract.py 来解压学生作业文件")
        return
    if not os.path.exists(homework_docx_path):
        print(f"警告：未找到以 '{homework_num}_' 开头的作业题目文件")
        print(f"在目录 '作业题目' 中查找的文件模式: {homework_num}_*.docx")
    else:
        print(f"✅ 找到作业题目文件: {os.path.basename(homework_docx_path)}")
    print("\n检查ollama服务连接...")
    test_response = call_ollama_api("测试连接", "gpt-oss:20b")
    if test_response is None:
        print("错误：无法连接到ollama服务，请确保ollama正在运行并且已安装gpt-oss:20b模型")
        return
    print("✅ ollama连接正常")
    print("\n读取学生信息...")
    students_df = read_student_info(excel_path)
    if students_df is None:
        return
    print("\n读取作业题目...")
    homework_requirements = None
    if os.path.exists(homework_docx_path):
        homework_requirements = read_homework_requirements(homework_docx_path)
        if homework_requirements is None:
            print("⚠️ 作业题目文件存在但读取失败")
    else:
        print("⚠️ 作业题目文件不存在，将跳过作业要求分析")
    print("\n第一步：使用AI分析作业要求...")
    requirements_analysis = None
    student_prompt_template = None
    if homework_requirements:
        requirements_analysis = analyze_homework_requirements(homework_requirements)
        if requirements_analysis:
            print("✅ 作业要求分析完成")
            update_requirements_analysis(homework_num, requirements_analysis, output_path)
        else:
            print("❌ 作业要求分析失败")
            update_requirements_analysis(homework_num, None, output_path)
    else:
        update_requirements_analysis(homework_num, None, output_path)
    print("\n第二步：生成学生代码分析prompt模板...")
    prompt_generation_time = 0
    if homework_requirements and requirements_analysis:
        import time
        start_time = time.time()
        student_prompt_template = generate_student_analysis_prompt(homework_requirements, requirements_analysis)
        end_time = time.time()
        prompt_generation_time = (end_time - start_time) / 60
        if student_prompt_template:
            print("✅ 学生代码分析prompt生成完成")
            update_prompt_template(student_prompt_template, prompt_generation_time, output_path)
        else:
            print("❌ 学生代码分析prompt生成失败")
            update_prompt_template(None, 0, output_path)
    else:
        print("⚠️ 跳过prompt生成（缺少作业要求或分析结果）")
        update_prompt_template(None, 0, output_path)
    print("\n开始AI分析学生作业...")
    student_analyses = process_homework_ai_analysis(homework_num, students_df, homework_requirements, output_path, student_prompt_template)
    print(f"\n最终整理分析报告...")
    save_analysis_to_markdown(homework_num, requirements_analysis, student_prompt_template, prompt_generation_time, student_analyses, output_path)
    print(f"\n🎉 AI分析完成！")
    print(f"📊 共分析了 {len(student_analyses)} 名学生的作业")
    print(f"📄 报告已保存到: {output_path}")


if __name__ == "__main__":
    main()
