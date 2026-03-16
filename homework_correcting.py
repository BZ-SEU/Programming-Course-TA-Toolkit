#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
学生作业人工批改辅助脚本

整体功能：
- 根据 Excel 学生名单，自动在“批改文件/”中定位每位学生的作业文件夹。
- 一键打开指定学生（或依次遍历全部学生）的源码文件，配合 IDE 或编辑器进行人工批改。
- 支持记录批改结果、标记未提交/文件缺失等情况，为后续统计和邮件反馈做准备。

使用方法：
    python homework_correcting.py Proj01

其中：
- Proj01 为作业代号，例如 Proj01/Proj02/...，需与作业目录及 Excel 名单对应。
- 运行前请确保：已用 homework_extract.py 完成解压，且根目录中存在对应的学生名单 Excel。
"""

import pandas as pd
import zipfile
import os
import sys
import subprocess
import shutil
import psutil
from pathlib import Path
from openpyxl import load_workbook


def read_student_info(excel_path):
    """
    读取Excel文件中的学生信息
    
    Args:
        excel_path (str): Excel文件路径
        
    Returns:
        pandas.DataFrame: 包含学号、姓名、邮箱的DataFrame
    """
    try:
        # 读取Excel文件，假设第一行是标题行
        df = pd.read_excel(excel_path)
        
        # 重命名列名以便统一处理
        if len(df.columns) >= 3:
            df.columns = ['学号', '姓名', '邮箱'] + list(df.columns[3:])
        else:
            raise ValueError("Excel文件列数不足，至少需要3列（学号、姓名、邮箱）")
            
        # 删除空行
        df = df.dropna(subset=['学号', '姓名'])
        
        print(f"成功读取学生信息，共 {len(df)} 名学生")
        return df
        
    except Exception as e:
        print(f"读取Excel文件失败: {e}")
        return None


def open_file(file_path):
    """
    使用Windows默认程序打开文件
    
    Args:
        file_path (str): 文件路径
        
    Returns:
        subprocess.Popen: 打开文件的进程对象
    """
    try:
        # 使用Windows的默认程序打开文件
        process = subprocess.Popen(['start', '', file_path], shell=True)
        print(f"已打开文件: {os.path.basename(file_path)}")
        return process
    except Exception as e:
        print(f"打开文件失败: {e}")
        return None


def close_files_by_path(file_paths):
    """
    关闭指定路径的文件
    
    Args:
        file_paths (list): 文件路径列表
    """
    closed_count = 0
    
    try:
        # 获取所有正在运行的进程
        for proc in psutil.process_iter(['pid', 'name', 'cmdline']):
            try:
                # 检查进程的命令行参数中是否包含我们要关闭的文件路径
                if proc.info['cmdline']:
                    cmdline = ' '.join(proc.info['cmdline'])
                    for file_path in file_paths:
                        # 标准化路径用于比较
                        normalized_file_path = os.path.normpath(os.path.abspath(file_path))
                        if normalized_file_path.lower() in cmdline.lower():
                            proc.terminate()
                            closed_count += 1
                            print(f"已关闭文件: {os.path.basename(file_path)}")
                            break
            except (psutil.NoSuchProcess, psutil.AccessDenied, psutil.ZombieProcess):
                pass
                
    except Exception as e:
        print(f"关闭文件时发生错误: {e}")
    
    if closed_count > 0:
        print(f"总共关闭了 {closed_count} 个文件")
    else:
        print("没有找到需要关闭的文件")


def delete_student_files(student_dir):
    """
    删除学生的临时文件目录
    
    Args:
        student_dir (Path): 学生文件目录路径
    """
    try:
        if student_dir.exists():
            shutil.rmtree(student_dir)
            print(f"已删除临时文件: {student_dir}")
        else:
            print(f"目录不存在: {student_dir}")
    except Exception as e:
        print(f"删除临时文件失败: {e}")


def clear_temp_folder(temp_dir):
    """
    清空临时文件夹的所有内容
    
    Args:
        temp_dir (Path): 临时文件夹路径
    """
    try:
        if temp_dir.exists():
            # 删除文件夹中的所有内容，但保留文件夹本身
            for item in temp_dir.iterdir():
                if item.is_file():
                    item.unlink()  # 删除文件
                elif item.is_dir():
                    shutil.rmtree(item)  # 删除子文件夹
            print(f"已清空临时文件夹: {temp_dir}")
        else:
            print(f"临时文件夹不存在: {temp_dir}")
    except Exception as e:
        print(f"清空临时文件夹失败: {e}")


def extract_student_homework(student_zip_path, temp_dir):
    """
    解压学生的作业压缩包
    
    Args:
        student_zip_path (str): 学生作业压缩包路径
        temp_dir (Path): 临时目录路径
        
    Returns:
        tuple: (解压出的文件路径列表, 学生目录路径)
    """
    extracted_files = []
    
    try:
        # 创建学生专用的子目录
        student_name = os.path.splitext(os.path.basename(student_zip_path))[0]
        student_dir = temp_dir
        os.makedirs(student_dir, exist_ok=True)
        
        with zipfile.ZipFile(student_zip_path, 'r') as student_zip:
            # 解压学生的作业文件
            student_zip.extractall(student_dir)
            
            # 获取解压出的所有文件
            for root, dirs, files in os.walk(student_dir):
                for file in files:
                    if file.endswith(('.zip', '.exe')):
                    #     os.remove(os.path.join(root, file))
                    #     print(f"已删除嵌套压缩包: {file}")
                        continue
                    file_path = os.path.join(root, file)
                    extracted_files.append(file_path)
                    
        return extracted_files, student_dir
        
    except zipfile.BadZipFile:
        print(f"    ❌ 学生压缩包损坏或格式错误: {student_zip_path}")
        return [], None
    except Exception as e:
        print(f"    ❌ 解压学生作业失败: {e}")
        return [], None


def read_score_file(score_path):
    """
    读取打分Excel文件，保持格式
    
    Args:
        score_path (str): 打分Excel文件路径
        
    Returns:
        openpyxl.Workbook: Excel工作簿对象
    """
    try:
        if not os.path.exists(score_path):
            print(f"打分文件不存在: {score_path}")
            return None
        
        # 使用openpyxl读取Excel文件以保持格式
        from openpyxl import load_workbook
        workbook = load_workbook(score_path)
        worksheet = workbook.active
        
        print(f"成功读取打分文件，共 {worksheet.max_row} 行")
        return workbook
        
    except Exception as e:
        print(f"读取打分文件失败: {e}")
        return None


def check_student_completed(workbook, student_id, student_name):
    """
    检查学生是否已经完成打分
    
    Args:
        workbook (openpyxl.Workbook): Excel工作簿对象
        student_id (str): 学号
        student_name (str): 姓名
        
    Returns:
        tuple: (是否已完成, 学生行号)
    """
    try:
        student_row = find_student_in_score_file(workbook, student_id, student_name)
        if student_row == -1:
            return False, -1
        
        worksheet = workbook.active
        
        # 检查F到L列是否都有分数
        for col in range(6, min(13, worksheet.max_column + 1)):  # F到L列
            # 获取满分，如果没有满分则跳过该列
            max_score = worksheet.cell(row=2, column=col).value
            if not max_score:
                continue
                
            # 检查当前分数
            current_score = worksheet.cell(row=student_row, column=col).value
            if current_score is None or str(current_score).strip() == '':
                return False, student_row  # 有空的分数列，未完成
        
        return True, student_row  # 所有分数列都有值，已完成
        
    except Exception as e:
        print(f"检查学生完成状态时发生错误: {e}")
        return False, -1


def find_student_in_score_file(workbook, student_id, student_name):
    """
    在打分文件中查找学生
    
    Args:
        workbook (openpyxl.Workbook): Excel工作簿对象
        student_id (str): 学号
        student_name (str): 姓名
        
    Returns:
        int: 学生在打分文件中的行号（1-based），如果找不到返回-1
    """
    try:
        worksheet = workbook.active
        # 从第3行开始查找（假设第1行是标题，第2行是满分）
        for row in range(3, worksheet.max_row + 1):
            # B列是学号（索引2），D列是姓名（索引4）
            cell_student_id = worksheet.cell(row=row, column=2).value
            cell_student_name = worksheet.cell(row=row, column=4).value
            
            if (str(cell_student_id).strip() == str(student_id).strip() and 
                str(cell_student_name).strip() == str(student_name).strip()):
                return row
        return -1
    except Exception as e:
        print(f"查找学生时发生错误: {e}")
        return -1


def display_score_info(workbook):
    """
    显示打分表格的相关信息
    
    Args:
        workbook (openpyxl.Workbook): Excel工作簿对象
    """
    try:
        worksheet = workbook.active
        print("\n=== 打分表格信息 ===")
        print("列标题（第1行）:")
        for col in range(1, min(13, worksheet.max_column + 1)):  # A到L列
            cell_value = worksheet.cell(row=1, column=col).value
            col_letter = chr(64 + col)
            print(f"  {col_letter}列: {cell_value}")
        
        # 显示第二行（满分信息）
        print("\n满分信息（第2行）:")
        for col in range(6, min(13, worksheet.max_column + 1)):  # F到L列
            cell_value = worksheet.cell(row=2, column=col).value
            col_letter = chr(64 + col)
            print(f"  {col_letter}列: {cell_value}")
                
    except Exception as e:
        print(f"显示打分信息时发生错误: {e}")


def input_student_score(workbook, student_row, student_name):
    """
    为学生输入评语和分数
    
    Args:
        workbook (openpyxl.Workbook): Excel工作簿对象
        student_row (int): 学生行号（1-based）
        student_name (str): 学生姓名
        
    Returns:
        openpyxl.Workbook: 更新后的工作簿对象
    """
    try:
        worksheet = workbook.active
        print(f"\n=== 为 {student_name} 打分 ===")
        
        # E列评语处理（逐行编辑）
        print("\n=== 评语编辑 ===")
        current_comment = worksheet.cell(row=student_row, column=5).value  # E列是索引5
        
        # 将现有评语按行分割
        if current_comment and str(current_comment).strip():
            current_lines = str(current_comment).split('\n')
        else:
            current_lines = []
        
        new_lines = []
        line_number = 1
        
        while True:
            print(f"\n第{line_number}行评语:")
            
            # 显示当前行内容
            if line_number <= len(current_lines):
                current_line = current_lines[line_number - 1].strip()
                if current_line:
                    new_line = current_line + input(f"  请输入第{line_number}行评语: {current_line}")
                else:
                    break  # 如果当前行为空，结束输入
            else:
                print("  当前内容: (空)")
                break
            
            # 输入新内容            
            if new_line.upper() == 'END':
                break
            elif new_line == '':
                # 保持原内容
                if line_number <= len(current_lines):
                    new_lines.append(current_lines[line_number - 1])
                else:
                    break  # 如果原来没有这一行且用户输入为空，结束
            else:
                # 使用新内容
                new_lines.append(new_line)
            
            line_number += 1
        
        # 更新评语
        if new_lines:
            final_comment = '\n'.join(new_lines)
            worksheet.cell(row=student_row, column=5).value = final_comment
            print(f"评语已更新")
        
        # F到L列分数处理
        print("\n=== 分数录入 ===")
        
        for col in range(6, min(13, worksheet.max_column - 2)):
            col_letter = chr(64 + col)
            
            # 获取满分
            max_score = worksheet.cell(row=2, column=col).value
            if not max_score:
                continue
            
            # 获取当前分数
            current_score = worksheet.cell(row=student_row, column=col).value
            
            print(f"\n{worksheet.cell(row=1, column=col).value} (满分: {max_score}):", end='')
            if current_score is not None and str(current_score).strip():
                print(f"  当前分数: {current_score}")
            
            while True:
                try:
                    score_input = input().strip()
                    if score_input == '':
                        break
                    
                    score = float(score_input)
                    if 0 <= score <= float(max_score):
                        worksheet.cell(row=student_row, column=col).value = score
                        print(f"  {col_letter}列分数已设置为: {score}")
                        break
                    else:
                        print(f"  分数应在0到{max_score}之间，请重新输入")
                except ValueError:
                    print("  请输入有效的数字")
        
        return workbook
        
    except Exception as e:
        print(f"输入分数时发生错误: {e}")
        return workbook


def save_score_file(workbook, score_path):
    """
    保存打分文件，保持原有格式
    
    Args:
        workbook (openpyxl.Workbook): Excel工作簿对象
        score_path (str): 保存路径
    """
    try:
        workbook.save(score_path)
        print(f"打分文件已保存: {score_path}")
    except Exception as e:
        print(f"保存打分文件失败: {e}")


def copy_homework_files_to_grading_folder(extract_folder, homework_num):
    """
    将学生作业文件从解压文件夹复制到批改文件夹
    
    Args:
        extract_folder (str): 解压作业文件夹路径
        homework_num (str): 作业编号，如"Proj01"
    """
    if not os.path.exists(extract_folder):
        print(f"错误：解压文件夹不存在: {extract_folder}")
        return False
    
    # 创建批改文件夹路径
    grading_folder = "批改文件/" + extract_folder.split('\\')[-1]
    
    try:
        # 创建批改文件夹（如果不存在）
        os.makedirs(grading_folder, exist_ok=True)
        
        # 获取解压文件夹中的所有学生文件夹
        student_folders = []
        for item in os.listdir(extract_folder):
            item_path = os.path.join(extract_folder, item)
            if os.path.isdir(item_path):
                student_folders.append(item)
        
        if not student_folders:
            print(f"解压文件夹中未找到学生文件夹: {extract_folder}")
            return False
        
        print(f"\n=== 复制学生作业文件到批改文件夹 ===")
        print(f"源文件夹: {extract_folder}")
        print(f"目标文件夹: {grading_folder}")
        print(f"找到 {len(student_folders)} 个学生文件夹")
        
        copied_count = 0
        skipped_count = 0
        
        for student_folder in student_folders:
            source_path = os.path.join(extract_folder, student_folder)
            target_path = os.path.join(grading_folder, student_folder)
            
            # 检查目标文件夹是否已存在
            if os.path.exists(target_path):
                print(f"  ⏩ 跳过 {student_folder} (已存在)")
                skipped_count += 1
                continue
            
            try:
                # 复制整个学生文件夹
                shutil.copytree(source_path, target_path)
                print(f"  ✅ 复制 {student_folder}")
                copied_count += 1
            except Exception as e:
                print(f"  ❌ 复制失败 {student_folder}: {e}")
        
        print(f"\n复制完成！")
        print(f"  新复制: {copied_count} 个文件夹")
        print(f"  已跳过: {skipped_count} 个文件夹")
        
        return True, grading_folder
        
    except Exception as e:
        print(f"复制过程中发生错误: {e}")
        return False


def process_student_files(files, student_name, student_dir, student_id, score_workbook, score_path):
    """
    处理学生的作业文件
    
    Args:
        files (list): 文件路径列表
        student_name (str): 学生姓名
        student_dir (Path): 学生文件目录路径
        student_id (str): 学号
        score_workbook (openpyxl.Workbook): 打分工作簿对象
        score_path (str): 打分文件路径
    """
    if not files:
        return
    
    print(f"    {student_name} 的作业文件:")
    for i, file_path in enumerate(files, 1):
        relative_path = os.path.relpath(file_path)
        print(f"      {i}. {relative_path}")
    
    opened_files = []  # 记录已打开的文件 (实际打开的路径——可能是复制到 cpp_files 的副本)
    # 记录需要复制回原目录的映射: (original_path, copied_path)
    files_to_copy_back = []

    # 准备 cpp_files 临时目录：按要求不再为每个学生创建子目录，直接使用 cpp_files 根目录
    try:
        cpp_root = Path("cpp_files")
        cpp_root.mkdir(parents=True, exist_ok=True)
    except Exception:
        cpp_root = None
    
    # 询问是否要打开文件
    while True:
        response = input(f"    选择操作: [a]打开所有文件, [s]选择文件打开, [n]跳过, [q]退出: ").lower()
        
        if response == 'q':
            return 'quit'
        elif response == 'n':
            break
        elif response == 'a':
            # 打开所有文件：.cpp/.h 先复制到 cpp_files 再打开副本，其他文件直接打开
            for file_path in files:
                try:
                    lower = file_path.lower()
                    if lower.endswith(('.cpp', '.h')) and cpp_root is not None:
                        # 保持相对路径结构
                        try:
                            rel = os.path.relpath(file_path, start=student_dir)
                        except Exception:
                            rel = os.path.basename(file_path)
                        target_path = cpp_root / rel
                        target_path.parent.mkdir(parents=True, exist_ok=True)
                        try:
                            shutil.copy2(file_path, target_path)
                        except Exception as e:
                            print(f"  ⚠️  复制到临时 cpp_files 失败: {e}")
                            # 尝试直接打开原文件
                            process = open_file(file_path)
                            if process:
                                opened_files.append(file_path)
                            continue
                        # 打开复制的副本
                        process = open_file(str(target_path))
                        if process:
                            opened_files.append(str(target_path))
                            files_to_copy_back.append((file_path, str(target_path)))
                    else:
                        process = open_file(file_path)
                        if process:
                            opened_files.append(file_path)
                except Exception as e:
                    print(f"  ⚠️ 打开文件时发生错误: {e}")
            break
        elif response == 's':
            # 选择性打开文件
            try:
                choice = input(f"    输入要打开的文件编号(1-{len(files)})，多个编号用逗号分隔: ")
                if choice.strip():
                    indices = [int(x.strip()) - 1 for x in choice.split(',')]
                    for idx in indices:
                        if 0 <= idx < len(files):
                            file_path = files[idx]
                            try:
                                lower = file_path.lower()
                                if lower.endswith(('.cpp', '.h')) and cpp_root is not None:
                                    try:
                                        rel = os.path.relpath(file_path, start=student_dir)
                                    except Exception:
                                        rel = os.path.basename(file_path)
                                    target_path = cpp_root / rel
                                    target_path.parent.mkdir(parents=True, exist_ok=True)
                                    try:
                                        shutil.copy2(file_path, target_path)
                                    except Exception as e:
                                        print(f"  ⚠️  复制到临时 cpp_files 失败: {e}")
                                        process = open_file(file_path)
                                        if process:
                                            opened_files.append(file_path)
                                        continue
                                    process = open_file(str(target_path))
                                    if process:
                                        opened_files.append(str(target_path))
                                        files_to_copy_back.append((file_path, str(target_path)))
                                else:
                                    process = open_file(file_path)
                                    if process:
                                        opened_files.append(file_path)
                            except Exception as e:
                                print(f"  ⚠️ 打开文件时发生错误: {e}")
                        else:
                            print(f"    无效编号: {idx + 1}")
                break
            except ValueError:
                print("    输入格式错误，请输入数字")
        else:
            print("    无效选择，请重新输入")
    
    # 如果打开了文件，询问是否批改完成
    if opened_files:
        print(f"\n    已打开 {len(opened_files)} 个文件，请进行批改...")
        
        while True:
            finished = input(f"    批改完成？[y]是(打分并关闭), [n]否(继续批改): ").lower()
            
            if finished == 'y':
                # 在打分文件中查找学生
                if score_workbook is not None:
                    student_row = find_student_in_score_file(score_workbook, student_id, student_name)
                    if student_row != -1:
                        print(f"在打分文件中找到学生: {student_name} (第{student_row}行)")
                        updated_workbook = input_student_score(score_workbook, student_row, student_name)
                        save_score_file(updated_workbook, score_path)
                    else:
                        print(f"⚠️ 在打分文件中未找到学生: {student_name} ({student_id})")
                
                # 关闭打开的程序（匹配的是已打开的副本或原文件路径）
                close_files_by_path(opened_files)

                # 将 cpp_files 中的副本复制回原始目录（覆盖原文件），然后逐个删除这些临时副本（不删除整个 cpp_files 根目录）
                if files_to_copy_back:
                    success_copies = 0
                    for original_path, copy_path in files_to_copy_back:
                        try:
                            shutil.copy2(copy_path, original_path)
                            success_copies += 1
                        except Exception as e:
                            print(f"  ❌ 将 {copy_path} 复制回 {original_path} 失败: {e}")
                    print(f"    ✅ 已将 {success_copies} 个 cpp/h 文件从 cpp_files 复制回原目录并覆盖")
                    # 清理该学生的临时副本文件（逐个删除），并尝试删除因此产生的空父目录直到 cpp_files 根目录
                    try:
                        if cpp_root is not None:
                            for _, copy_path in files_to_copy_back:
                                try:
                                    p = Path(copy_path)
                                    if p.exists():
                                        p.unlink()
                                        # 向上尝试删除空父目录，但不要删除 cpp_root 本身
                                        parent = p.parent
                                        while parent.exists() and parent != cpp_root:
                                            try:
                                                parent.rmdir()
                                            except OSError:
                                                break
                                            parent = parent.parent
                                except Exception as e:
                                    print(f"  ⚠️ 删除临时文件 {copy_path} 失败: {e}")
                    except Exception as e:
                        print(f"  ⚠️ 清理临时 cpp_files 副本时发生错误: {e}")

                print(f"    ✅ {student_name} 的作业批改完成！")
                break
            elif finished == 'n':
                print(f"    继续批改 {student_name} 的作业...")
                break
            else:
                print("    请输入 'y' 或 'n'")
    
    return None


def find_and_process_homework(extract_folder_path, students_df, score_path):
    """
    在解压文件夹中查找学生作业文件并处理
    
    Args:
        extract_folder_path (str): 解压作业文件夹路径
        students_df (pandas.DataFrame): 学生信息DataFrame
        score_path (str): 打分文件路径
    """
    if not os.path.exists(extract_folder_path):
        print(f"错误：解压文件夹不存在: {extract_folder_path}")
        print("请先运行 homework_extract.py 来解压学生作业文件")
        return
    
    # 读取打分文件
    score_workbook = read_score_file(score_path)
    if score_workbook is None:
        print("⚠️ 无法读取打分文件，将跳过打分功能")
    
    try:
        # 获取解压文件夹中所有文件和子文件夹
        if not os.path.isdir(extract_folder_path):
            print(f"错误：路径不是一个文件夹: {extract_folder_path}")
            return
            
        # 列出所有内容
        all_items = os.listdir(extract_folder_path)
        print(f"解压文件夹中共有 {len(all_items)} 个项目")
        
        # 遍历每个学生
        for index, student in students_df.iterrows():
            student_id = str(student['学号']).strip()
            student_name = str(student['姓名']).strip()
            student_email = str(student['邮箱']).strip()
            
            print(f"\n正在处理第 {index + 1} 名学生: {student_name} ({student_id})")
            
            # 检查学生是否已经完成打分
            if score_workbook is not None:
                is_completed, student_row = check_student_completed(score_workbook, student_id, student_name)
                if is_completed:
                    print(f"  ✅ {student_name}({student_id}) 已完成打分，跳过")
                    continue
                elif student_row == -1:
                    print(f"  ⚠️ {student_name}({student_id}) 不在打分表中")
            
            # 构建期望的文件夹名模式
            expected_pattern = f"{student_id}-{student_name}"
            
            # 查找匹配的学生文件夹
            matching_folders = []
            for item in all_items:
                item_path = os.path.join(extract_folder_path, item)
                # 检查是否是文件夹且名称包含"学号-姓名"模式
                if os.path.isdir(item_path) and expected_pattern in item:
                    matching_folders.append(item_path)
            
            if not matching_folders:
                print(f"  ❌ {student_name}({student_id}) 未找到作业文件夹")
                continue
            
            # 处理找到的学生文件夹
            for student_folder_path in matching_folders:
                try:
                    # 获取学生文件夹中的所有文件
                    student_files = []
                    for root, dirs, files in os.walk(student_folder_path):
                        for file in files:
                            # 跳过压缩包和可执行文件
                            if file.endswith(('.zip', '.exe')):
                                continue
                            # 跳过临时文件和隐藏文件
                            if not file.startswith('.') and not file.startswith('~'):
                                file_path = os.path.join(root, file)
                                student_files.append(file_path)
                    
                    if student_files:
                        # 处理学生的作业文件
                        result = process_student_files(student_files, student_name, student_folder_path, 
                                                     student_id, score_workbook, score_path)
                        if result == 'quit':
                            print("用户选择退出程序")
                            return
                    else:
                        print(f"      ❌ 学生文件夹为空或无有效文件")
                    
                except Exception as e:
                    print(f"    ❌ 处理学生文件夹失败: {e}")
            
            # 询问是否继续下一个学生
            if index < len(students_df) - 1:
                continue_input = input("  按Enter继续下一个学生，输入'q'退出: ")
                if continue_input.lower() == 'q':
                    print("用户选择退出程序")
                    break

        
    except Exception as e:
        print(f"处理文件夹时发生错误: {e}")


def main():
    """主函数"""
    print("=== 学生作业处理程序 ===")
    
    # 在这里指定Excel文件路径
    excel_path = "students.xlsx"  # 学生信息Excel文件路径
    
    # 检查命令行参数
    if len(sys.argv) != 2:
        print("使用方法: python homework_correcting.py <作业代号>")
        print("示例: python homework_correcting.py Proj01")
        return
    
    homework_num = sys.argv[1]
    
    # 检查Excel文件是否存在
    if not os.path.exists(excel_path):
        print(f"错误：Excel文件不存在: {excel_path}")
        print("请确保Excel文件存在，并在代码中正确指定路径")
        return
    
    # 读取学生信息
    students_df = read_student_info(excel_path)
    if students_df is None:
        return
    
    # 显示前几行学生信息用于确认
    print("\n学生信息预览:")
    print(students_df.head())
    
    # 询问是否继续
    confirm = input(f"\n确认处理 {len(students_df)} 名学生的作业? (y/n): ")
    if confirm.lower() != 'y':
        print("程序已取消")
        return
    
    # 查找解压后的作业文件夹
    parent_folder_path = '学生提交作业'
    folder_start = f'2025-2026秋季-{homework_num}'
    extract_folder = None
    for entry in os.listdir(parent_folder_path):
        entry_path = os.path.join(parent_folder_path, entry)
        if os.path.isdir(entry_path) and entry.startswith(folder_start):
            extract_folder = entry_path
            break
    
    if not extract_folder:
        print(f"错误：未找到解压作业文件夹。")
        print("请先运行 homework_extract.py 来解压学生作业文件")
        return

    score_path = f'打分情况\\eval_{homework_num}.xlsx'
    
    print(f"作业文件夹: {extract_folder}")
    print(f"打分文件路径: {score_path}")
    
    # 复制学生作业文件到批改文件夹
    print(f"\n检查是否需要复制作业文件到批改文件夹...")
    copy_success, homework_dir = copy_homework_files_to_grading_folder(extract_folder, homework_num)
    if copy_success:
        print("✅ 作业文件复制完成，可以开始批改")
    else:
        print("⚠️ 作业文件复制过程中出现问题，但可以继续批改")
    
    find_and_process_homework(homework_dir, students_df, score_path)


if __name__ == "__main__":
    main()