#!/usr/bin/env python3

import csv
import os
import re
import subprocess
import sys
from datetime import datetime
from pathlib import Path


RAM_TOTAL = 128 * 1024

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent
CSV_PATH = REPO_ROOT / "memory_usage.csv"


def run_command(args):
    result = subprocess.run(
        args,
        capture_output=True,
        text=True,
        check=True,
    )

    return result.stdout.strip()


def get_git_info():
    try:
        commit = run_command([
            "git",
            "-C",
            str(REPO_ROOT),
            "rev-parse",
            "--short",
            "HEAD",
        ])

        dirty = os.environ.get("SAKURA_BUILD_DIRTY")
        if dirty not in ("YES", "NO"):
            status = run_command(["git", "-C", str(REPO_ROOT), "status", "--porcelain"])
            dirty = "YES" if status else "NO"

        return commit, dirty

    except Exception:
        return "unknown", "unknown"


def read_elf_size(elf_path):
    output = run_command([
        "rx-elf-size",
        str(elf_path),
    ])

    lines = [
        line
        for line in output.splitlines()
        if line.strip()
    ]

    if len(lines) < 2:
        raise RuntimeError(
            "Unexpected rx-elf-size output"
        )

    fields = lines[-1].split()

    text_size = int(fields[0])
    data_size = int(fields[1])
    bss_size = int(fields[2])

    return (
        text_size,
        data_size,
        bss_size,
    )


def read_elf_layout(elf_path):
    output = run_command([
        "rx-elf-nm",
        "-n",
        str(elf_path),
    ])

    symbols = {}

    for line in output.splitlines():
        match = re.match(
            r"^([0-9a-fA-F]+)\s+\S\s+(\S+)$",
            line.strip(),
        )

        if not match:
            continue

        symbols[match.group(2)] = int(
            match.group(1),
            16,
        )

    data_start = symbols.get("_data")
    static_end = symbols.get("_end")
    interrupt_stack_top = symbols.get("_istack")

    if (
        data_start is None or
        static_end is None or
    interrupt_stack_top is None or
    not (
        data_start <
        static_end <
        interrupt_stack_top <=
        RAM_TOTAL
        )
    ):
        return None, None

    return (
        static_end - data_start,
        interrupt_stack_top - static_end,
    )


def main():
    if len(sys.argv) != 2:
        print(
            "usage: log_sakura_memory.py <elf>"
        )
        return 1

    elf_path = Path(sys.argv[1])

    if not elf_path.exists():
        print(
            f"ELF not found: {elf_path}"
        )
        return 1

    text_size, data_size, bss_size = \
        read_elf_size(elf_path)

    static_span, dynamic_span = \
        read_elf_layout(elf_path)

    static_ram = (
        data_size +
        bss_size
    )

    ram_free = (
        RAM_TOTAL -
        static_ram
    )

    ram_usage_percent = (
        static_ram *
        100.0 /
        RAM_TOTAL
    )

    commit, dirty = get_git_info()

    file_exists = CSV_PATH.exists()

    with CSV_PATH.open(
        "a",
        newline="",
    ) as file:

        writer = csv.writer(file)

        if not file_exists:
            writer.writerow([
                "timestamp",
                "commit",
                "dirty",
                "text",
                "data",
                "bss",
                "static_ram",
                "ram_free",
                "ram_usage_percent",
                "static_span",
                "dynamic_span",
            ])

        writer.writerow([
            datetime.now().isoformat(
                timespec="seconds"
            ),
            commit,
            dirty,
            text_size,
            data_size,
            bss_size,
            static_ram,
            ram_free,
            f"{ram_usage_percent:.2f}",
            static_span if static_span is not None else "",
            dynamic_span if dynamic_span is not None else "",
        ])

    print(
        "Memory:"
        f" text={text_size}"
        f" data={data_size}"
        f" bss={bss_size}"
        f" static_ram={static_ram}"
        f" free={ram_free}"
        f" ({ram_usage_percent:.2f}%)"
        f" static_span={static_span}"
        f" dynamic_span={dynamic_span}"
    )

    return 0


if __name__ == "__main__":
    sys.exit(main())
