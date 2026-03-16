#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
学生作业一键解压脚本

整体功能：
- 从“学习通”等平台下载的总压缩包中，自动识别并解压每位学生的作业压缩文件。
- 支持多层嵌套压缩包（例如学生作业里再套一层 zip/rar/7z）。
- 根据作业代号，将作业解压并整理到统一的目录结构中，方便后续批改。

使用方法：
    python homework_extract.py Proj01

其中：
- Proj01 为作业代号/文件夹名，对应“学生提交作业/2025-2026秋季-Proj01_...”目录。
- 脚本会在“批改文件/”下创建相应作业的解压目录，并按学号-姓名归类学生作业。
"""

import os
import sys
import zipfile
import rarfile
import shutil
from pathlib import Path


def is_archive_file(file_path):
    """
    判断文件是否为压缩包
    
    Args:
        file_path (str): 文件路径
        
    Returns:
        bool: 是否为支持的压缩包格式
    """
    file_path = file_path.lower()
    return (file_path.endswith('.zip') or 
            file_path.endswith('.rar') or 
            file_path.endswith('.7z'))


def extract_archive(archive_path, extract_to):
    """
    解压压缩包到指定目录
    
    Args:
        archive_path (str): 压缩包路径
        extract_to (str): 解压目标目录
        
    Returns:
        bool: 解压是否成功
    """
    try:
        archive_path_lower = archive_path.lower()
        
        if archive_path_lower.endswith('.zip'):
            with zipfile.ZipFile(archive_path, 'r') as zip_ref:
                zip_ref.extractall(extract_to)
                print(f"  ✅ 解压ZIP文件: {os.path.basename(archive_path)}")
                return True
                
        elif archive_path_lower.endswith('.rar'):
            try:
                with rarfile.RarFile(archive_path, 'r') as rar_ref:
                    rar_ref.extractall(extract_to)
                    print(f"  ✅ 解压RAR文件: {os.path.basename(archive_path)}")
                    return True
            except rarfile.Error as e:
                print(f"  ❌ RAR解压失败: {e}")
                return False
        
        return False
        
    except Exception as e:
        print(f"  ❌ 解压失败 {os.path.basename(archive_path)}: {e}")
        return False


def extract_nested_archives(directory, max_depth=10, current_depth=0):
    """
    递归解压目录中的所有嵌套压缩包
    
    Args:
        directory (str): 要处理的目录
        max_depth (int): 最大递归深度，防止无限递归
        current_depth (int): 当前递归深度
        
    Returns:
        int: 解压的压缩包数量
    """
    if current_depth >= max_depth:
        print(f"  ⚠️ 达到最大递归深度 {max_depth}，停止解压")
        return 0
    
    extracted_count = 0
    archives_found = []
    
    # 查找当前目录中的所有压缩包
    for root, dirs, files in os.walk(directory):
        for file in files:
            file_path = os.path.join(root, file)
            if is_archive_file(file_path):
                archives_found.append(file_path)
    
    # 解压找到的压缩包
    for archive_path in archives_found:
        try:
            # 创建解压目录（去掉压缩包扩展名）
            archive_name = os.path.splitext(os.path.basename(archive_path))[0]
            extract_dir = os.path.join(os.path.dirname(archive_path), archive_name)
            
            # 如果目录已存在，添加序号
            counter = 1
            original_extract_dir = extract_dir
            while os.path.exists(extract_dir):
                extract_dir = f"{original_extract_dir}_{counter}"
                counter += 1
            
            os.makedirs(extract_dir, exist_ok=True)
            
            # 解压压缩包
            if extract_archive(archive_path, extract_dir):
                extracted_count += 1
                
                # 检查解压出的内容是否为空
                if not os.listdir(extract_dir):
                    print(f"  ⚠️ 压缩包为空，删除目录: {archive_name}")
                    os.rmdir(extract_dir)
                else:
                    # 递归处理解压出的目录
                    nested_count = extract_nested_archives(extract_dir, max_depth, current_depth + 1)
                    extracted_count += nested_count
                
                # 删除原压缩包文件
                try:
                    os.remove(archive_path)
                    print(f"  🗑️ 删除原压缩包: {os.path.basename(archive_path)}")
                except Exception as e:
                    print(f"  ⚠️ 删除原压缩包失败: {e}")
            else:
                # 解压失败，删除空目录
                if os.path.exists(extract_dir) and not os.listdir(extract_dir):
                    os.rmdir(extract_dir)
                    
        except Exception as e:
            print(f"  ❌ 处理压缩包时发生错误 {os.path.basename(archive_path)}: {e}")
    
    return extracted_count


def clean_empty_directories(directory):
    """
    清理空目录
    
    Args:
        directory (str): 要清理的根目录
        
    Returns:
        int: 清理的空目录数量
    """
    removed_count = 0
    
    # 从最深层开始清理，避免删除了子目录后父目录变空
    for root, dirs, files in os.walk(directory, topdown=False):
        for dir_name in dirs:
            dir_path = os.path.join(root, dir_name)
            try:
                if not os.listdir(dir_path):  # 目录为空
                    os.rmdir(dir_path)
                    print(f"  🗑️ 删除空目录: {os.path.relpath(dir_path, directory)}")
                    removed_count += 1
            except Exception as e:
                print(f"  ⚠️ 删除空目录失败 {dir_path}: {e}")
    
    return removed_count


def organize_files(directory):
    """
    整理文件结构，将单独的文件移动到合适的位置
    
    Args:
        directory (str): 要整理的目录
    """
    try:
        print(f"\n📁 整理文件结构...")
        
        for root, dirs, files in os.walk(directory):
            # 如果某个目录只有一个子目录且没有文件，考虑扁平化
            if len(dirs) == 1 and len(files) == 0:
                single_subdir = os.path.join(root, dirs[0])
                # 检查子目录的名称是否过于冗余
                if dirs[0].startswith(os.path.basename(root)):
                    print(f"  📁 发现冗余目录结构: {os.path.relpath(single_subdir, directory)}")
                    # 可以在这里实现扁平化逻辑，但要小心避免覆盖
    
    except Exception as e:
        print(f"  ❌ 整理文件时发生错误: {e}")


def extract_homework(homework_num, output_dir=None):
    """
    解压指定作业编号的压缩包
    
    Args:
        homework_num (str): 作业编号，如 "Proj01"
        output_dir (str): 输出目录，默认为 "解压作业/{homework_num}"
        
    Returns:
        bool: 解压是否成功
    """
    # 定义文件夹路径
    folder_path = '学生提交作业'

    # 定义文件名的开头部分
    file_start = f'2025-2026秋季-{homework_num}'

    # 初始化变量，用于存储找到的文件路径
    found_file_path = None

    # 遍历文件夹中的文件
    for filename in os.listdir(folder_path):
        # 检查文件名是否以指定的开头部分开始
        if filename.startswith(file_start):
            # 如果找到符合条件的文件，记录其路径
            found_file_path = os.path.join(folder_path, filename)
            break

    # 检查是否找到了文件
    if found_file_path:
        zip_path = found_file_path
    else:
        print(f"❌ 作业压缩包不存在: {zip_path}")
        return False
  
    # 设置输出目录
    if output_dir is None:
        output_dir = zip_path[:-4]
    
    output_path = Path(output_dir)
    
    # 如果输出目录已存在，询问是否覆盖
    if output_path.exists():
        response = input(f"输出目录已存在: {output_path}\n是否删除并重新解压? (y/n): ")
        if response.lower() == 'y':
            try:
                shutil.rmtree(output_path)
                print(f"✅ 已删除原有目录")
            except Exception as e:
                print(f"❌ 删除目录失败: {e}")
                return False
        else:
            print("取消解压操作")
            return False
    
    # 创建输出目录
    output_path.mkdir(parents=True, exist_ok=True)
    
    print(f"📦 开始解压作业: {homework_num}")
    print(f"📥 源文件: {zip_path}")
    print(f"📁 输出目录: {output_path.absolute()}")
    print("-" * 50)
    
    try:
        # 第一步：解压主压缩包
        print(f"🔄 解压主压缩包...")
        if not extract_archive(zip_path, str(output_path)):
            print(f"❌ 主压缩包解压失败")
            return False
        
        # 第二步：递归解压所有嵌套压缩包
        print(f"\n🔄 处理嵌套压缩包...")
        total_extracted = extract_nested_archives(str(output_path))
        
        # 第三步：清理空目录
        print(f"\n🧹 清理空目录...")
        removed_dirs = clean_empty_directories(str(output_path))
        
        # 第四步：整理文件结构
        organize_files(str(output_path))
        
        print(f"\n" + "=" * 50)
        print(f"✅ 解压完成!")
        print(f"📊 统计信息:")
        print(f"   - 解压的压缩包数量: {total_extracted + 1}")  # +1 for main archive
        print(f"   - 清理的空目录数量: {removed_dirs}")
        print(f"   - 输出目录: {output_path.absolute()}")
        
        # 显示目录结构概览
        print(f"\n📂 目录结构概览:")
        try:
            for root, dirs, files in os.walk(str(output_path)):
                level = root.replace(str(output_path), '').count(os.sep)
                indent = '  ' * level
                print(f"{indent}{os.path.basename(root)}/")
                if level < 2:  # 只显示前两层目录的文件
                    subindent = '  ' * (level + 1)
                    for file in files[:5]:  # 最多显示5个文件
                        print(f"{subindent}{file}")
                    if len(files) > 5:
                        print(f"{subindent}... 还有 {len(files) - 5} 个文件")
                if level >= 1:  # 限制显示深度
                    dirs.clear()
        except Exception as e:
            print(f"显示目录结构时发生错误: {e}")
        
        return True
        
    except Exception as e:
        print(f"❌ 解压过程中发生错误: {e}")
        return False


def main():
    """主函数"""
    print("=== 学生作业一键解压工具 ===")
    
    # 检查命令行参数
    if len(sys.argv) != 2:
        print("使用方法: python homework_extract.py <作业代号>")
        print("示例: python homework_extract.py Proj01")
        return
    
    homework_num = sys.argv[1]
    
    # 检查必要的库是否安装
    try:
        import rarfile
    except ImportError as e:
        print("❌ 缺少必要的库，请安装:")
        print("pip install rarfile py7zr")
        print(f"错误信息: {e}")
        return
    
    # 开始解压
    success = extract_homework(homework_num)
    
    if success:
        print(f"\n🎉 {homework_num} 作业解压完成!")
    else:
        print(f"\n❌ {homework_num} 作业解压失败!")


if __name__ == "__main__":
    main()