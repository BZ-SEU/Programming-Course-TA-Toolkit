#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
学生作业批量邮件发送脚本

整体功能：
- 读取学生名单（含邮箱）、批改结果及 AI 分析报告、参考答案等信息。
- 使用 Jinja2 邮件模板为每位学生生成个性化反馈邮件（包含分数、评语、代码差异等）。
- 通过 SMTP 批量发送邮件，可选择测试模式（只生成不发送 / 发送到测试邮箱）。

使用方法：
    # 实际发送（请谨慎使用）
    python homework_mail_sender.py Proj06

    # 测试模式（不真正群发，或仅发给测试地址，具体以脚本参数为准）
    python homework_mail_sender.py Proj06 --test

其中：
- Proj06 为作业代号，对应本次要发送反馈的作业。
- 运行前请在配置中正确设置发件人邮箱、SMTP 服务器信息，并准备好对应作业的参考答案和分析报告。
"""

import pandas as pd
import os
import sys
from pathlib import Path
from openpyxl import load_workbook
from email.header import Header
from email.mime.multipart import MIMEMultipart
from email.mime.text import MIMEText
from email.mime.base import MIMEBase
from email import encoders
from email.utils import formataddr
import smtplib
from jinja2 import Template, Environment, FileSystemLoader
import html
import markdown
import re
from time import sleep
import difflib


class EmailSettings:
    """邮件配置类"""
    def __init__(self):
        self.SMTP_HOST = "smtp.qq.com"
        self.SMTP_PORT = 465
        self.SMTP_USER = "123456789@qq.com"  # 请填入您的QQ邮箱
        self.SMTP_PASSWORD = "abcdefg"  # 请填入授权码
        self.SENDER_NAME = "计算思维与程序实践I-助教-xxx"  # 发件人名称


class HomeworkEmailSender:
    """作业邮件发送器"""
    
    def __init__(self, settings: EmailSettings):
        self.settings = settings
        self.smtp = None
        
    def connect(self):
        """连接SMTP服务器"""
        try:
            self.smtp = smtplib.SMTP_SSL(self.settings.SMTP_HOST, self.settings.SMTP_PORT)
            self.smtp.login(self.settings.SMTP_USER, self.settings.SMTP_PASSWORD)
            print("邮件服务器连接成功")
            return True
        except Exception as e:
            print(f"邮件服务器连接失败: {e}")
            return False
    
    def disconnect(self):
        """断开SMTP连接"""
        if self.smtp:
            self.smtp.quit()
            print("邮件服务器连接已断开")
    
    def create_message(self, to_email, subject, html_content, attachments=None):
        """创建邮件消息"""
        message = MIMEMultipart()
        message["From"] = formataddr((self.settings.SENDER_NAME, self.settings.SMTP_USER))
        message["To"] = to_email
        message["Subject"] = Header(subject, "utf-8")
        
        # 添加HTML内容
        message.attach(MIMEText(html_content, "html", "utf-8"))
        
        # 添加附件
        if attachments:
            for file_path in attachments:
                if os.path.exists(file_path):
                    with open(file_path, "rb") as attachment:
                        part = MIMEBase('application', 'octet-stream')
                        part.set_payload(attachment.read())
                        encoders.encode_base64(part)
                        part.add_header(
                            'Content-Disposition',
                            f'attachment; filename= {os.path.basename(file_path)}'
                        )
                        message.attach(part)
        
        return message
    
    def send_email(self, message, to_email):
        """发送邮件"""
        try:
            if self.smtp:
                self.smtp.sendmail(self.settings.SMTP_USER, [to_email], message.as_string())
                return True
            else:
                print("SMTP连接未建立")
                return False
        except Exception as e:
            print(f"发送邮件失败: {e}")
            return False


def read_student_info(excel_path):
    """
    读取学生信息Excel文件
    
    Args:
        excel_path (str): Excel文件路径
        
    Returns:
        pandas.DataFrame: 学生信息
    """
    try:
        # 使用转换器确保学号列作为字符串读取，防止科学记数法解析
        converters = {0: str}  # 第一列（学号列）作为字符串读取
        
        # 先尝试用转换器读取
        try:
            df = pd.read_excel(excel_path, converters=converters)
        except:
            # 如果转换器失败，尝试普通读取
            df = pd.read_excel(excel_path, dtype=str)
        
        if len(df.columns) >= 3:
            df.columns = ['学号', '姓名', '邮箱'] + list(df.columns[3:])
        
        # 如果第一列不是学号，尝试按位置指定
        if '学号' not in df.columns:
            df.columns = ['学号', '姓名', '邮箱'] + list(df.columns[3:])
        
        # 确保学号列为字符串格式，处理可能的科学记数法
        if '学号' in df.columns:
            df['学号'] = df['学号'].astype(str)
            # 处理可能的科学记数法转换问题
            df['学号'] = df['学号'].apply(lambda x: format_student_id(x))
        
        df = df.dropna(subset=['学号', '姓名'])
        # 过滤掉学号为空的行
        df = df[df['学号'].str.strip() != '']
        df = df[df['学号'].str.strip() != 'nan']
        
        print(f"成功读取学生信息，共 {len(df)} 名学生")
        return df
    except Exception as e:
        print(f"读取学生信息失败: {e}")
        return None


def format_student_id(student_id):
    """
    格式化学号，处理可能的科学记数法问题
    
    Args:
        student_id: 原始学号
        
    Returns:
        str: 格式化后的学号
    """
    try:
        # 转为字符串
        id_str = str(student_id).strip()
        
        # 如果是nan或None，返回空字符串
        if id_str.lower() in ['nan', 'none', '']:
            return ""
        
        # 如果包含小数点且看起来像科学记数法的结果，尝试恢复
        if '.' in id_str and 'e' not in id_str.lower():
            # 移除小数点和后面的0
            if id_str.endswith('.0'):
                id_str = id_str[:-2]
        
        # 特殊处理：如果原始值是数字但包含字母（如615250E01被解析为科学记数法）
        # 检查是否是被误解析的科学记数法
        try:
            # 如果能转换为浮点数，检查是否应该恢复为包含字母的学号
            float_val = float(student_id)
            # 如果原始输入看起来像学号（长度合理且为正数）
            if float_val > 0 and len(str(int(float_val))) >= 8:
                # 可能是科学记数法被误解析，保持字符串形式
                if float_val == int(float_val):
                    id_str = str(int(float_val))
                else:
                    # 如果有小数部分，可能是误解析，保持原字符串
                    id_str = str(student_id).strip()
        except ValueError:
            # 不能转换为数字，保持原字符串（可能包含字母）
            pass
            
        return id_str
        
    except Exception as e:
        return str(student_id).strip()


def read_score_file(score_path):
    """
    读取打分Excel文件
    
    Args:
        score_path (str): 打分文件路径
        
    Returns:
        openpyxl.Workbook: Excel工作簿
    """
    try:
        if not os.path.exists(score_path):
            print(f"打分文件不存在: {score_path}")
            return None
        
        workbook = load_workbook(score_path)
        print(f"成功读取打分文件: {score_path}")
        return workbook
    except Exception as e:
        print(f"读取打分文件失败: {e}")
        return None


def get_class_average_scores(workbook):
    """
    计算班级平均分数
    
    Args:
        workbook: Excel工作簿
        
    Returns:
        dict: 各科目的平均分信息
    """
    try:
        worksheet = workbook.active
        
        # 获取题目信息 (第1行：题目名称，第2行：满分)
        subjects_info = {}
        for col in range(6, worksheet.max_column + 1):  # F到L列
            subject_name = worksheet.cell(row=1, column=col).value
            max_score = worksheet.cell(row=2, column=col).value
            
            if subject_name and max_score is not None:
                subjects_info[subject_name] = {
                    'max_score': max_score,
                    'scores': [],
                    'col': col
                }
        
        # 统计所有学生的分数 (第3行到第32行)
        valid_students = 0
        for row in range(3, 33):  # 第3行到第32行
            # 检查这一行是否有学生信息
            student_id = worksheet.cell(row=row, column=2).value
            student_name = worksheet.cell(row=row, column=4).value
            
            if student_id and student_name:  # 有效学生行
                valid_students += 1
                
                # 获取该学生各科分数
                for subject_name, subject_info in subjects_info.items():
                    col = subject_info['col']
                    score = worksheet.cell(row=row, column=col).value
                    if score is not None:
                        subject_info['scores'].append(score)
                    else:
                        subject_info['scores'].append(0)  # 空分数当作0处理
        
        # 计算平均分和平均得分率
        class_averages = {}
        total_class_score = 0
        total_max_score = 0
        
        for subject_name, subject_info in subjects_info.items():
            scores = subject_info['scores']
            max_score = subject_info['max_score']
            
            if scores:
                avg_score = sum(scores) / len(scores)
                avg_rate = (avg_score / max_score * 100) if max_score > 0 else 0
                
                class_averages[subject_name] = {
                    'avg_score': avg_score,
                    'max_score': max_score,
                    'avg_rate': avg_rate
                }
                
                total_class_score += avg_score
                total_max_score += max_score
        
        # 计算总体平均得分率
        total_avg_rate = (total_class_score / total_max_score * 100) if total_max_score > 0 else 0
        
        return {
            'subjects': class_averages,
            'total_avg_score': total_class_score,
            'total_max_score': total_max_score,
            'total_avg_rate': total_avg_rate,
            'valid_students': valid_students
        }
        
    except Exception as e:
        print(f"计算班级平均分失败: {e}")
        return None


def get_student_scores(workbook, student_id, student_name):
    """
    获取学生的分数和评语
    
    Args:
        workbook: Excel工作簿
        student_id: 学号
        student_name: 姓名
        
    Returns:
        dict: 学生成绩信息
    """
    try:
        worksheet = workbook.active
        
        # 查找学生行
        student_row = -1
        for row in range(3, worksheet.max_row + 1):
            cell_student_id = worksheet.cell(row=row, column=2).value
            cell_student_name = worksheet.cell(row=row, column=4).value
            
            # 格式化Excel中的学号，处理可能的科学记数法问题
            formatted_cell_id = format_student_id(cell_student_id) if cell_student_id else ""
            formatted_input_id = format_student_id(student_id)
            
            if (formatted_cell_id == formatted_input_id and 
                str(cell_student_name).strip() == str(student_name).strip()):
                student_row = row
                break
        
        if student_row == -1:
            return None
        
        # 获取评语
        comment = worksheet.cell(row=student_row, column=5).value or ""
        
        # 获取各科分数
        scores = {}
        total_score = 0
        max_total = 0
        
        for col in range(6, worksheet.max_column + 1):  # F到L列
            # 获取题目名称和满分
            subject_name = worksheet.cell(row=1, column=col).value
            max_score = worksheet.cell(row=2, column=col).value
            current_score = worksheet.cell(row=student_row, column=col).value
            
            if subject_name and max_score is not None:
                scores[subject_name] = {
                    'score': current_score if current_score is not None else 0,
                    'max_score': max_score
                }
                if current_score is not None:
                    total_score = total_score + float(current_score)
                max_total = max_total + float(max_score)
        
        return {
            'comment': comment,
            'scores': scores,
            'total_score': total_score,
            'max_total': max_total
        }
        
    except Exception as e:
        print(f"获取学生成绩失败: {e}")
        return None


def convert_markdown_to_html(markdown_file_path):
    """
    将Markdown文件转换为HTML格式
    
    Args:
        markdown_file_path (str): Markdown文件路径
        
    Returns:
        str: 转换后的HTML内容，如果失败返回None
    """
    try:
        if not os.path.exists(markdown_file_path):
            print(f"参考答案文件不存在: {markdown_file_path}")
            return None
        
        with open(markdown_file_path, 'r', encoding='utf-8') as f:
            markdown_content = f.read()
        
        # 配置markdown扩展
        extensions = [
            'markdown.extensions.tables',
            'markdown.extensions.fenced_code',
            'markdown.extensions.codehilite'
        ]
        
        # 转换为HTML
        html_content = markdown.markdown(markdown_content, extensions=extensions)
        
        # 添加数学公式支持的CSS和JS
        math_support = """
        <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/KaTeX/0.13.11/katex.min.css">
        <script defer src="https://cdnjs.cloudflare.com/ajax/libs/KaTeX/0.13.11/katex.min.js"></script>
        <script defer src="https://cdnjs.cloudflare.com/ajax/libs/KaTeX/0.13.11/contrib/auto-render.min.js"></script>
        <script>
            document.addEventListener("DOMContentLoaded", function() {
                renderMathInElement(document.body, {
                    delimiters: [
                        {left: '$$', right: '$$', display: true},
                        {left: '$', right: '$', display: false}
                    ]
                });
            });
        </script>
        <style>
            .reference-answer {
                border: 2px solid #007acc;
                border-radius: 8px;
                padding: 20px;
                margin: 20px 0;
                background-color: #f8f9fa;
            }
            .reference-answer h1 {
                color: #007acc;
                border-bottom: 2px solid #007acc;
                padding-bottom: 10px;
            }
            .reference-answer h2 {
                color: #005c99;
                margin-top: 25px;
            }
            .reference-answer table {
                border-collapse: collapse;
                width: 100%;
                margin: 15px 0;
            }
            .reference-answer table th,
            .reference-answer table td {
                border: 1px solid #ddd;
                padding: 8px;
                text-align: left;
            }
            .reference-answer table th {
                background-color: #f2f2f2;
                font-weight: bold;
            }
            .reference-answer pre {
                background-color: #f4f4f4;
                padding: 10px;
                border-radius: 4px;
                overflow-x: auto;
            }
            .reference-answer code {
                background-color: #f4f4f4;
                padding: 2px 4px;
                border-radius: 3px;
                font-family: 'Courier New', monospace;
            }
            .reference-answer blockquote {
                border-left: 4px solid #007acc;
                margin: 15px 0;
                padding-left: 15px;
                color: #666;
                font-style: italic;
            }
        </style>
        """
        
        # 包装HTML内容
        wrapped_html = f"""
        <div class="reference-answer">
            {math_support}
            {html_content}
        </div>
        """
        
        return wrapped_html
        
    except Exception as e:
        print(f"转换Markdown文件失败: {e}")
        return None


def find_student_ai_analysis(homework_num, student_name, student_id):
    """
    从AI分析报告中提取学生个人报告
    
    Args:
        homework_num (str): 作业编号，如"Proj00"
        student_name (str): 学生姓名
        student_id (str): 学号
        
    Returns:
        str: 学生个人AI分析报告的Markdown内容，如果未找到返回None
    """
    try:
        # 可能的AI分析报告文件路径
        possible_paths = [
            f"AI分析报告/{homework_num}_AI分析报告.md",
            f"AI分析报告/{homework_num.upper()}_AI分析报告.md",
            f"AI分析报告/{homework_num.lower()}_AI分析报告.md"
        ]
        
        ai_report_file = None
        for path in possible_paths:
            if os.path.exists(path):
                ai_report_file = path
                break
        
        if not ai_report_file:
            print(f"未找到 {homework_num} 的AI分析报告文件")
            return None
        
        # 读取AI分析报告文件
        with open(ai_report_file, 'r', encoding='utf-8') as f:
            report_content = f.read()
        
        # 查找学生个人报告的开始标记
        # 格式: ## 学生姓名 (学号)
        formatted_student_id = format_student_id(student_id)
        student_header_pattern = f"## {student_name} ({formatted_student_id})"
        
        # 查找学生报告的开始位置
        start_index = report_content.find(student_header_pattern)
        if start_index == -1:
            # 如果找不到，尝试原始学号格式
            original_pattern = f"## {student_name} ({student_id})"
            start_index = report_content.find(original_pattern)
            if start_index == -1:
                print(f"在AI分析报告中未找到学生 {student_name} ({formatted_student_id}) 的报告")
                return None
            student_header_pattern = original_pattern
        
        # 查找下一个学生报告的开始位置（以 "## " 开头且包含学号格式的行）
        next_start = start_index + len(student_header_pattern)
        
        # 使用正则表达式查找下一个学生报告
        import re
        next_student_pattern = r'\n## .+ \([0-9A-Z]+\)'
        next_match = re.search(next_student_pattern, report_content[next_start:])
        
        if next_match:
            end_index = next_start + next_match.start()
            student_report = report_content[start_index:end_index].strip()
        else:
            # 如果没有找到下一个学生，就取到文件末尾
            student_report = report_content[start_index:].strip()
        
        print(f"✅ 成功提取 {student_name} 的AI分析报告 ({len(student_report)} 字符)")
        return student_report
        
    except Exception as e:
        print(f"提取学生AI分析报告失败: {e}")
        return None


def convert_student_ai_analysis_to_html(ai_analysis_content):
    """
    将学生AI分析报告转换为HTML格式
    
    Args:
        ai_analysis_content (str): Markdown格式的AI分析内容
        
    Returns:
        str: 转换后的HTML内容
    """
    try:
        if not ai_analysis_content:
            return None
        
        # 配置markdown扩展
        extensions = [
            'markdown.extensions.tables',
            'markdown.extensions.fenced_code',
            'markdown.extensions.codehilite'
        ]
        
        # 转换为HTML
        html_content = markdown.markdown(ai_analysis_content, extensions=extensions)
        
        # 添加样式
        styled_html = f"""
        <div class="ai-analysis-report">
            <style>
                .ai-analysis-report {{
                    border: 2px solid #ff6b35;
                    border-radius: 8px;
                    padding: 20px;
                    margin: 20px 0;
                    background-color: #fff8f5;
                }}
                .ai-analysis-report h2 {{
                    color: #ff6b35;
                    border-bottom: 2px solid #ff6b35;
                    padding-bottom: 10px;
                    margin-top: 0;
                }}
                .ai-analysis-report h3 {{
                    color: #e55a2b;
                    margin-top: 20px;
                }}
                .ai-analysis-report table {{
                    border-collapse: collapse;
                    width: 100%;
                    margin: 15px 0;
                    font-size: 0.9em;
                }}
                .ai-analysis-report table th,
                .ai-analysis-report table td {{
                    border: 1px solid #ddd;
                    padding: 8px;
                    text-align: left;
                }}
                .ai-analysis-report table th {{
                    background-color: #ffede6;
                    font-weight: bold;
                }}
                .ai-analysis-report pre {{
                    background-color: #f5f5f5;
                    padding: 10px;
                    border-radius: 4px;
                    overflow-x: auto;
                    font-size: 0.9em;
                }}
                .ai-analysis-report code {{
                    background-color: #f5f5f5;
                    padding: 2px 4px;
                    border-radius: 3px;
                    font-family: 'Courier New', monospace;
                }}
                .ai-analysis-report blockquote {{
                    border-left: 4px solid #ff6b35;
                    margin: 15px 0;
                    padding-left: 15px;
                    color: #666;
                    font-style: italic;
                    background-color: #ffeee8;
                    padding: 10px 15px;
                }}
                .ai-analysis-report ul, .ai-analysis-report ol {{
                    margin: 10px 0;
                    padding-left: 20px;
                }}
                .ai-analysis-report li {{
                    margin: 5px 0;
                }}
            </style>
            {html_content}
        </div>
        """
        
        return styled_html
        
    except Exception as e:
        print(f"转换AI分析报告失败: {e}")
        return None


def compare_homework_files(homework_num, student_id, student_name):
    """
    比较学生提交的原始作业和批改后的作业文件差异
    
    Args:
        homework_num (str): 作业编号，如"Proj01"
        student_id (str): 学号
        student_name (str): 学生姓名
        
    Returns:
        str: HTML格式的文件差异报告，如果没有差异或出错返回None
    """

    try:
        # 查找原始提交文件夹
        parent_folder_path = '学生提交作业'
        folder_start = f'2025-2026秋季-{homework_num}'
        original_homework_folder = None
        
        if os.path.exists(parent_folder_path):
            for entry in os.listdir(parent_folder_path):
                entry_path = os.path.join(parent_folder_path, entry)
                if os.path.isdir(entry_path) and entry.startswith(folder_start):
                    original_homework_folder = entry_path
                    break

        # 查找批改文件夹
        parent_folder_path = '批改文件'
        folder_start = f'2025-2026秋季-{homework_num}'
        grading_folder = None
        if os.path.exists(parent_folder_path):
            for entry in os.listdir(parent_folder_path):
                entry_path = os.path.join(parent_folder_path, entry)
                if os.path.isdir(entry_path) and entry.startswith(folder_start):
                    grading_folder = entry_path
                    break
    
        if not os.path.exists(original_homework_folder) or not os.path.exists(grading_folder):
            print(f"无法找到原始文件夹或批改文件夹")
            print(f"原始文件夹: {original_homework_folder} (存在: {os.path.exists(original_homework_folder)})")
            print(f"批改文件夹: {grading_folder} (存在: {os.path.exists(grading_folder)})")
            return None

        # 查找学生文件夹
        formatted_student_id = format_student_id(student_id)
        possible_folder_names = [
            f"{formatted_student_id}-{student_name}",
            f"{formatted_student_id}_{student_name}",
            formatted_student_id,
            student_name
        ]
        
        original_student_folder = None
        grading_student_folder = None
        
        # 在原始文件夹中查找学生文件夹
        for item in os.listdir(original_homework_folder):
            item_path = os.path.join(original_homework_folder, item)
            if os.path.isdir(item_path):
                if any(pattern in item for pattern in [formatted_student_id, student_name]):
                    original_student_folder = item_path
                    break
        
        # 在批改文件夹中查找学生文件夹
        for item in os.listdir(grading_folder):
            item_path = os.path.join(grading_folder, item)
            if os.path.isdir(item_path):
                if any(pattern in item for pattern in [formatted_student_id, student_name]):
                    grading_student_folder = item_path
                    break
        
        if not original_student_folder or not grading_student_folder:
            print(f"未找到学生 {student_name} 的原始文件夹或批改文件夹")
            return None
        
        # 获取.h和.cpp文件
        def get_source_files(folder_path):
            source_files = {}
            for root, dirs, files in os.walk(folder_path):
                for file in files:
                    if file.endswith(('.h', '.cpp')):
                        file_path = os.path.join(root, file)
                        relative_path = os.path.relpath(file_path, folder_path)
                        source_files[relative_path] = file_path
            return source_files
        
        original_files = get_source_files(original_student_folder)
        grading_files = get_source_files(grading_student_folder)
        
        if not original_files and not grading_files:
            return None
        
        # 比较文件差异
        differences = []
        all_files = set(original_files.keys()) | set(grading_files.keys())
        
        for file_name in sorted(all_files):
            original_path = original_files.get(file_name)
            grading_path = grading_files.get(file_name)
            
            file_diff = compare_single_file(file_name, original_path, grading_path)
            if file_diff:
                differences.append(file_diff)
        
        if not differences:
            return None
        
        # 生成HTML格式的差异报告
        html_diff = generate_diff_html(differences)
        return html_diff
        
    except Exception as e:
        print(f"比较文件差异失败: {e}")
        return None


def compare_single_file(file_name, original_path, grading_path):
    """
    比较单个文件的差异
    
    Args:
        file_name (str): 文件名
        original_path (str): 原始文件路径（可能为None）
        grading_path (str): 批改文件路径（可能为None）
        
    Returns:
        dict: 文件差异信息，如果没有差异返回None
    """
    try:
        # 读取文件内容
        original_lines = []
        grading_lines = []
        
        if original_path and os.path.exists(original_path):
            try:
                with open(original_path, 'r', encoding='utf-8') as f:
                    original_lines = f.readlines()
            except UnicodeDecodeError:
                try:
                    with open(original_path, 'r', encoding='gbk') as f:
                        original_lines = f.readlines()
                except:
                    with open(original_path, 'r', encoding='latin-1') as f:
                        original_lines = f.readlines()
        
        if grading_path and os.path.exists(grading_path):
            try:
                with open(grading_path, 'r', encoding='utf-8') as f:
                    grading_lines = f.readlines()
            except UnicodeDecodeError:
                try:
                    with open(grading_path, 'r', encoding='gbk') as f:
                        grading_lines = f.readlines()
                except:
                    with open(grading_path, 'r', encoding='latin-1') as f:
                        grading_lines = f.readlines()
        
        # 如果文件内容相同，返回None
        if original_lines == grading_lines:
            return None
        
        # 生成差异
        diff = list(difflib.unified_diff(
            original_lines,
            grading_lines,
            fromfile=f"原始/{file_name}",
            tofile=f"批改/{file_name}",
            lineterm=""
        ))
        
        if not diff:
            return None
        
        return {
            'file_name': file_name,
            'status': get_file_status(original_path, grading_path),
            'diff': diff,
            'original_exists': original_path is not None and os.path.exists(original_path),
            'grading_exists': grading_path is not None and os.path.exists(grading_path)
        }
        
    except Exception as e:
        print(f"比较文件 {file_name} 失败: {e}")
        return None


def get_file_status(original_path, grading_path):
    """
    获取文件状态
    
    Args:
        original_path (str): 原始文件路径
        grading_path (str): 批改文件路径
        
    Returns:
        str: 文件状态（新增、删除、修改）
    """
    original_exists = original_path and os.path.exists(original_path)
    grading_exists = grading_path and os.path.exists(grading_path)
    
    if original_exists and grading_exists:
        return "修改"
    elif not original_exists and grading_exists:
        return "新增"
    elif original_exists and not grading_exists:
        return "删除"
    else:
        return "未知"


def generate_diff_html(differences):
    """
    生成HTML格式的差异报告
    
    Args:
        differences (list): 文件差异列表
        
    Returns:
        str: HTML格式的差异报告
    """
    try:
        html_parts = []
        
        html_parts.append("""
        <div class="file-differences">
            <style>
                .file-differences {
                    border: 2px solid #28a745;
                    border-radius: 8px;
                    padding: 20px;
                    margin: 20px 0;
                    background-color: #f8fff9;
                    font-family: monospace;
                }
                .file-differences h3 {
                    color: #28a745;
                    border-bottom: 2px solid #28a745;
                    padding-bottom: 10px;
                    margin-top: 0;
                }
                .file-header {
                    background-color: #e9ecef;
                    padding: 10px;
                    margin: 15px 0 5px 0;
                    border-radius: 4px;
                    font-weight: bold;
                }
                .file-status {
                    display: inline-block;
                    padding: 2px 8px;
                    border-radius: 3px;
                    font-size: 0.8em;
                    margin-left: 10px;
                }
                .status-modified { background-color: #fff3cd; color: #856404; }
                .status-added { background-color: #d4edda; color: #155724; }
                .status-deleted { background-color: #f8d7da; color: #721c24; }
                .diff-content {
                    background-color: #f8f9fa;
                    padding: 10px;
                    border-radius: 4px;
                    overflow-x: auto;
                    white-space: pre-wrap;
                    font-size: 0.85em;
                    line-height: 1.2;
                }
                .diff-line-added {
                    background-color: #d4f6d4;
                    color: #0d5016;
                }
                .diff-line-removed {
                    background-color: #f6d4d4;
                    color: #501016;
                }
                .diff-line-context {
                    color: #666;
                }
                .diff-line-header {
                    background-color: #e9ecef;
                    color: #495057;
                    font-weight: bold;
                }
            </style>
            <h3>📝 作业文件修改记录</h3>
        """)
        
        for diff_info in differences:
            file_name = diff_info['file_name']
            status = diff_info['status']
            diff_lines = diff_info['diff']
            
            # 状态样式
            status_class = {
                "修改": "status-modified",
                "新增": "status-added", 
                "删除": "status-deleted"
            }.get(status, "status-modified")
            
            html_parts.append(f"""
            <div class="file-header">
                📄 {html.escape(file_name)}
                <span class="file-status {status_class}">{status}</span>
            </div>
            """)
            
            if diff_lines:
                html_parts.append('<div class="diff-content">')
                
                for line in diff_lines:
                    escaped_line = html.escape(line)
                    if line.startswith('+++') or line.startswith('---') or line.startswith('@@'):
                        html_parts.append(f'<div class="diff-line-header">{escaped_line}</div>')
                    elif line.startswith('+'):
                        html_parts.append(f'<div class="diff-line-added">{escaped_line}</div>')
                    elif line.startswith('-'):
                        html_parts.append(f'<div class="diff-line-removed">{escaped_line}</div>')
                    else:
                        html_parts.append(f'<div class="diff-line-context">{escaped_line}</div>')
                
                html_parts.append('</div>')
            
            html_parts.append('<br>')
        
        html_parts.append('</div>')
        
        return ''.join(html_parts)
        
    except Exception as e:
        print(f"生成差异HTML失败: {e}")
        return None


def find_student_homework_files(homework_num, student_id, student_name):
    """
    查找学生的作业文件
    
    Args:
        homework_num (str): 作业编号，如"Proj00"
        student_id (str): 学号
        student_name (str): 学生姓名
        
    Returns:
        list: 学生作业文件路径列表，如果未找到返回空列表
    """
    try:
        # 查找解压后的作业文件夹
        parent_folder_path = '批改文件'
        folder_start = f'2025-2026秋季-{homework_num}'
        extract_folder = None
        for entry in os.listdir(parent_folder_path):
            entry_path = os.path.join(parent_folder_path, entry)
            if os.path.isdir(entry_path) and entry.startswith(folder_start):
                homework_folder = entry_path
                break
        
        if not os.path.exists(homework_folder):
            print(f"解压文件夹不存在: {homework_folder}")
            return []
        
        # 查找学生文件夹，可能的格式：学号-姓名
        formatted_student_id = format_student_id(student_id)
        possible_folder_names = [
            f"{formatted_student_id}-{student_name}",
            f"{formatted_student_id}_{student_name}",
            formatted_student_id,
            student_name
        ]
        
        student_folder = None
        for folder_name in possible_folder_names:
            folder_path = os.path.join(homework_folder, folder_name)
            if os.path.exists(folder_path) and os.path.isdir(folder_path):
                student_folder = folder_path
                break
        
        if not student_folder:
            # 尝试模糊匹配（包含学号或姓名的文件夹）
            for item in os.listdir(homework_folder):
                item_path = os.path.join(homework_folder, item)
                if os.path.isdir(item_path):
                    # 检查文件夹名是否包含格式化后的学号或姓名
                    if formatted_student_id in item or student_name in item:
                        student_folder = item_path
                        break
        
        if not student_folder:
            return []
        
        # 获取文件夹中的所有文件
        file_paths = []
        for root, dirs, files in os.walk(student_folder):
            for file in files:
                # 跳过临时文件和隐藏文件
                if not file.startswith('.') and not file.startswith('~'):
                    file_path = os.path.join(root, file)
                    file_paths.append(file_path)
        
        return file_paths
        
    except Exception as e:
        print(f"查找学生作业文件失败: {e}")
        return []


def find_reference_answer_file(homework_num):
    """
    查找参考答案文件
    
    Args:
        homework_num (str): 作业编号，如"Proj00"
        
    Returns:
        str: 参考答案文件路径，如果未找到返回None
    """
    # 可能的路径列表
    possible_paths = [
        f"参考答案/{homework_num.lower()}-solution.md",
        f"solution/{homework_num.lower()}/{homework_num.lower()}-solution.md", 
        f"参考答案/{homework_num}-solution.md",
        f"solution/{homework_num}/{homework_num}-solution.md"
    ]
    
    for path in possible_paths:
        if os.path.exists(path):
            return path
    
    print(f"未找到 {homework_num} 的参考答案文件")
    return None


def create_email_template():
    """创建邮件模板"""
    try:
        # 创建Jinja2环境，指定模板文件所在目录
        template_dir = os.path.dirname(os.path.abspath(__file__))
        env = Environment(loader=FileSystemLoader(template_dir))
        
        # 加载模板文件
        template = env.get_template('mail_template.jinja')
        return template
    except Exception as e:
        print(f"加载邮件模板失败: {e}")
        return None


def send_homework_emails(homework_num, preview_mode=False, send_to_self=False, include_reference=True):
    """
    发送作业邮件
    
    Args:
        homework_num (str): 作业编号
        preview_mode (bool): 预览模式，不实际发送
        send_to_self (bool): 是否发送给自己测试
        include_reference (bool): 是否包含参考答案
    """
    # 文件路径
    students_file = "students.xlsx"
    score_file = f"打分情况/eval_{homework_num}.xlsx"
    
    # 检查文件是否存在
    if not os.path.exists(students_file):
        print(f"学生信息文件不存在: {students_file}")
        return
    
    if not os.path.exists(score_file):
        print(f"打分文件不存在: {score_file}")
        return
    
    # 读取参考答案（如果需要）
    reference_html = None
    if include_reference:
        reference_file = find_reference_answer_file(homework_num)
        if reference_file:
            reference_html = convert_markdown_to_html(reference_file)
            if reference_html:
                print(f"✅ 成功加载参考答案: {reference_file}")
            else:
                print(f"⚠️  参考答案转换失败: {reference_file}")
        else:
            print(f"⚠️  未找到参考答案文件，将不包含参考答案")
    
    # 读取数据
    students_df = read_student_info(students_file)
    score_workbook = read_score_file(score_file)
    
    if students_df is None or score_workbook is None:
        print("无法读取必要文件，程序退出")
        return
    
    # 计算班级平均分
    class_averages = get_class_average_scores(score_workbook)
    if class_averages:
        print(f"✅ 成功计算班级平均分 (有效学生: {class_averages['valid_students']} 人)")
        print(f"📊 班级总体平均得分率: {class_averages['total_avg_rate']:.1f}%")
    else:
        print("⚠️  计算班级平均分失败")
        class_averages = None
    
    # 邮件设置
    email_settings = EmailSettings()
    if not email_settings.SMTP_USER or not email_settings.SMTP_PASSWORD:
        print("请在EmailSettings类中配置邮箱信息")
        return

    
    # 创建邮件模板
    email_template = create_email_template()
    if email_template is None:
        print("无法加载邮件模板，程序退出")
        return
    
    # 创建输出目录
    output_dir = Path("generated_emails")
    output_dir.mkdir(exist_ok=True)
    
    sent_count = 0
    skip_count = 0

    # 遍历学生
    for index, student in students_df.iterrows():
        # 创建邮件发送器
        sender = HomeworkEmailSender(email_settings)
        
        if not preview_mode:
            if not sender.connect():
                return
        
        student_id = format_student_id(student['学号'])
        student_name = str(student['姓名']).strip()
        student_email = str(student['邮箱']).strip()
            
        print(f"\n处理第 {index + 1} 名学生: {student_name} ({student_id})")
        
        # 获取学生成绩
        score_info = get_student_scores(score_workbook, student_id, student_name)
        
        if score_info is None:
            print(f"  ❌ 未找到 {student_name} 的成绩信息")
            skip_count += 1
            continue
        
        # 检查是否有分数
        if score_info['total_score'] == 0:
            print(f"  ⚠️  {student_name} 总分为0，跳过发送")
            skip_count += 1
            continue
        
        # 计算得分率
        score_rate = (score_info['total_score'] / score_info['max_total'] * 100) if score_info['max_total'] > 0 else 0
        
        # 获取AI分析报告（如果有参考答案）
        ai_analysis_html = None
        if include_reference:
            ai_analysis_text = find_student_ai_analysis(homework_num, student_name, student_id)
            if ai_analysis_text:
                ai_analysis_html = convert_student_ai_analysis_to_html(ai_analysis_text)
                if ai_analysis_html:
                    print(f"  📋 已加载AI分析报告")
        
        # 比较原始作业和批改作业的差异
        file_differences_html = None
        try:
            file_differences_html = compare_homework_files(homework_num, student_id, student_name)
            if file_differences_html:
                print(f"  🔍 已生成文件差异比较报告")
            else:
                print(f"  📄 未发现文件修改或无法比较")
        except Exception as e:
            print(f"  ⚠️  文件比较出错: {e}")
        
        # 查找学生作业文件作为附件
        student_files = find_student_homework_files(homework_num, student_id, student_name)
        if student_files:
            print(f"  📎 找到 {len(student_files)} 个作业文件作为附件")
            for file_path in student_files:
                file_name = os.path.basename(file_path)
                print(f"    - {file_name}")
        else:
            print(f"  📁 未找到学生作业文件")
        
        # 渲染邮件内容
        html_content = email_template.render(
            homework_name=f"Proj{homework_num}",
            student_name=student_name,
            total_score=score_info['total_score'],
            max_total=score_info['max_total'],
            score_rate=f"{score_rate:.1f}",
            scores=score_info['scores'],
            comment=score_info['comment'],
            sender_name="助教",
            authority="东南大学吴健雄学院",
            custom_signature="最后一次作业！感谢大家一学期的配合！！祝大家期末愉快！！！（泪目）",
            reference_answer=reference_html,  # 添加参考答案
            homework_num=homework_num,  # 添加作业编号
            class_averages=class_averages,  # 添加班级平均分数据
            ai_analysis=ai_analysis_html,  # 添加AI分析报告
            file_differences=file_differences_html,  # 添加文件差异比较
            has_attachments=bool(student_files)  # 是否有附件
        )
        
        # 保存邮件内容到文件
        email_file = output_dir / f"{index:02d}-{student_id}-{student_name}.html"
        email_file.write_text(html_content, encoding='utf-8')
        
        print(f"  📧 邮件内容已生成: {email_file}")
        print(f"  📊 总分: {score_info['total_score']:.1f}/{score_info['max_total']:.1f}")
        
        if preview_mode:
            print(f"  👁️  预览模式，不发送邮件")
            continue
        
        # 确定收件人
        if send_to_self:
            recipient = email_settings.SMTP_USER
            print(f"  📮 测试模式，发送给自己: {recipient}")
        else:
            recipient = student_email
            print(f"  📮 发送给学生: {recipient}")
        
        # 创建并发送邮件
        subject = f"{homework_num} 作业反馈 - {student_name}"
        message = sender.create_message(recipient, subject, html_content, student_files)
        
        if sender.send_email(message, recipient):
            print(f"  ✅ 邮件发送成功")
            sent_count += 1
            sleep(10)  # 避免发送过快
        else:
            print(f"  ❌ 邮件发送失败")

        if not preview_mode:
            sender.disconnect()
        
        # 如果是发送给自己的测试，只发一封
        if send_to_self:
            break

    
    print(f"\n=== 邮件发送完成 ===")
    print(f"成功发送: {sent_count} 封")
    print(f"跳过发送: {skip_count} 封")
    print(f"邮件内容保存在: {output_dir.absolute()}")


def main():
    """主函数"""
    print("=== 作业邮件发送程序 ===")
    
    if len(sys.argv) < 2:
        print("使用方法:")
        print("  python homework_mail_sender.py <作业编号> [--preview] [--test] [--no-reference]")
        print("示例:")
        print("  python homework_mail_sender.py Proj01")
        print("  python homework_mail_sender.py Proj01 --preview      # 预览模式")
        print("  python homework_mail_sender.py Proj01 --test         # 发送给自己测试")
        print("  python homework_mail_sender.py Proj01 --no-reference # 不包含参考答案")
        return
    
    homework_num = sys.argv[1]
    preview_mode = "--preview" in sys.argv
    send_to_self = "--test" in sys.argv
    include_reference = "--no-reference" not in sys.argv
    
    if preview_mode:
        print("🔍 预览模式：只生成邮件内容，不实际发送")
    elif send_to_self:
        print("🧪 测试模式：发送邮件给自己")
    else:
        print("📧 正常模式：发送邮件给所有学生")
    
    if include_reference:
        print("📖 将包含参考答案")
    else:
        print("📄 仅包含成绩反馈，不包含参考答案")
    
    # 确认继续
    if not preview_mode:
        confirm = input(f"\n确认发送 {homework_num} 的作业反馈邮件? (y/n): ")
        if confirm.lower() != 'y':
            print("程序已取消")
            return
    
    send_homework_emails(homework_num, preview_mode, send_to_self, include_reference)


if __name__ == "__main__":
    main()