#!/usr/bin/env python3
"""
Helper script to prepare coverage data for upload.
"""

import subprocess
import os
import glob
from shutil import which


def get_llvm_tool_binary_name(tool: str) -> str:
    """
    Retrieves the binary name of an LLVM tool for the current system,
    preferring the version matching the compiler in CXX (e.g., clang++-16).
    """
    possible_binary_names = []
    cxx_version = os.environ.get('CXX', '').rpartition('-')[2]
    if cxx_version.isdigit():
        possible_binary_names.append(f"{tool}-{cxx_version}")
    possible_binary_names.append(tool)
    possible_binary_names.extend(
        [f"{tool}-{x}" for x in range(30, 7, -1)])

    for binary_name in possible_binary_names:
        if which(binary_name) is not None:
            return binary_name

    raise LookupError(f"Could not find {tool} binary.")


def merge_llvm_data():
    """
    Merges together the llvm profile data

    llvm-profdata merge --output=merged.profdata profiles/*
    """
    subprocess_cmd = [
        get_llvm_tool_binary_name("llvm-profdata"), "merge", "--output=merged.profdata"
    ]
    subprocess_cmd.extend(glob.glob('profiles/*'))

    subprocess.check_call(subprocess_cmd)


def prepare_clang_coverage_data():
    """
    Prepare clang/llvm profile data.
    """
    binary_paths = [
        "unittests/Feature/VaRAFeatureTests",
        "unittests/Utils/VaRAVariantUtilsTests",
        "bin/fm-viewer",
    ]

    merge_llvm_data()

    subprocess_cmd = [
        get_llvm_tool_binary_name("llvm-cov"), "show", "-instr-profile=merged.profdata"
    ]

    subprocess_cmd.extend(
        ['--object=' + str(binary) for binary in binary_paths])

    with open('coverage.txt', 'w', encoding='utf-8') as out_file:
        subprocess.check_call(subprocess_cmd, stdout=out_file)


def prepare_gcc_coverage_data():
    """
    Prepare gcc profile data.
    """
    # everything is handled automatically by codecov upload


def main():
    """
    Run the necessary coverage preparation steps.
    """
    if os.environ['CXX'].startswith("clang"):
        prepare_clang_coverage_data()
    else:
        prepare_gcc_coverage_data()


if __name__ == "__main__":
    main()
