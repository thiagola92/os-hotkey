#!/usr/bin/env python
import os
import shutil
import sys
from pathlib import Path

GDEXTENSION_NAME = "os_keystroke"
OUTPUT_DIR = "demo/addons/os_keystroke/lib/"
LIB_DIR = "lib/"
SRC_DIR = "src/"

os.environ["SCONS_CACHE"] = ".scons-cache/"

env = SConscript("godot-cpp/SConstruct")
platform = env["platform"]
target = env["target"]
suffix = env["suffix"]
arch = env["arch"]
lib_suffix = env.subst("$SHLIBSUFFIX")
sources = Glob(f"{SRC_DIR}/*.cpp")


# Copy files to destination directory.
def copy_lib(pattern: str, dest_dir: str):
    Path(dest_dir).mkdir(exist_ok=True)

    dest = Path(dest_dir).absolute()
    src = list(Path(".").glob(pattern))

    for f in src:
        if f.is_file():
            shutil.copy(f, dest)
        elif f.is_dir():
            d = dest.joinpath(f.name)
            shutil.copytree(f, d, dirs_exist_ok=True)


if platform == "linux":
    env.Append(
        LIBS=["xcb-xinput", "xcb-keysyms"],
        LIBPATH=[LIB_DIR],
        CPPDEFINES=["OS_LINUX"],
        RPATH=["."],
    )

    copy_lib(f"{LIB_DIR}/*.so*", f"{OUTPUT_DIR}{platform}/")

    sources += Glob(f"{SRC_DIR}/{platform}/*.cpp")
    library = env.SharedLibrary(
        f"{OUTPUT_DIR}{platform}/{GDEXTENSION_NAME}{suffix}{lib_suffix}",
        source=sources,
    )
elif platform == "windows":
    env.Append(
        LIBS=["User32.lib"],
        LIBPATH=[LIB_DIR],
        CPPDEFINES=["OS_WINDOWS"],
    )

    # Remove prefix added when SCons detect that is being built in a Linux.
    env["SHLIBPREFIX"] = ""

    sources += Glob(f"{SRC_DIR}/{platform}/*.cpp")
    library = env.SharedLibrary(
        f"{OUTPUT_DIR}{platform}/{GDEXTENSION_NAME}{suffix}{lib_suffix}",
        source=sources,
    )
else:
    print(f"No support for this operating system: {platform}", file=sys.stderr)
    sys.exit(1)

Default(library)
