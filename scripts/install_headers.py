#!/usr/bin/env python3
"""
安装头文件处理脚本
在安装过程中移除测试相关的代码
"""

import os
import re
import shutil
from pathlib import Path

def remove_test_code_from_file(file_path):
    """从单个文件中移除测试代码"""
    with open(file_path, 'r', encoding='utf-8') as f:
        content = f.read()

    # 移除 test_config.h 包含
    content = re.sub(
        r'#ifndef MYUTILS_BUILD_LIBRARY\s*\n\s*#include "test_config\.h"\s*\n\s*#endif',
        '',
        content
    )

    # 移除 friend class 测试声明
    content = re.sub(
        r'#ifndef MYUTILS_BUILD_LIBRARY\s*\n\s*friend class myutils::mytest::[^;]+;\s*\n\s*#endif',
        '',
        content
    )

    # 移除简单的 test_config.h 包含
    content = re.sub(r'#include "test_config\.h"', '', content)

    # 移除简单的 friend class 测试声明
    content = re.sub(r'friend class myutils::mytest::[^;]+;', '', content)

    # 清理多余的空行
    content = re.sub(r'\n\s*\n\s*\n', '\n\n', content)

    return content

def process_headers_for_installation(src_dir, dest_dir):
    """处理头文件用于安装"""
    src_path = Path(src_dir)
    dest_path = Path(dest_dir)

    # 确保目标目录存在
    dest_path.mkdir(parents=True, exist_ok=True)

    # 查找所有头文件
    header_files = []
    for ext in ['*.h', '*.hpp']:
        header_files.extend(src_path.rglob(ext))

    processed_count = 0
    for header_file in header_files:
        # 计算相对路径
        rel_path = header_file.relative_to(src_path)
        dest_file = dest_path / rel_path

        # 确保目标目录存在
        dest_file.parent.mkdir(parents=True, exist_ok=True)

        # 处理文件内容
        processed_content = remove_test_code_from_file(header_file)

        # 写入处理后的文件
        with open(dest_file, 'w', encoding='utf-8') as f:
            f.write(processed_content)

        processed_count += 1
        print(f"Processed: {rel_path}")

    print(f"Total processed files: {processed_count}")

def main():
    """主函数"""
    # 源目录和目标目录
    src_dirs = [
        'src/utils/include',
        'src/tensor/include',
        'src/umat/include',
        'src/exp/include'
    ]

    dest_base = 'include'

    for src_dir in src_dirs:
        if os.path.exists(src_dir):
            module_name = Path(src_dir).parts[1]  # 获取模块名 (utils, tensor, etc.)
            dest_dir = os.path.join(dest_base, module_name)
            print(f"Processing {src_dir} -> {dest_dir}")
            process_headers_for_installation(src_dir, dest_dir)

if __name__ == '__main__':
    main()
