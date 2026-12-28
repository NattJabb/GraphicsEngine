"""Prepare and build the Windows x64 demo. Requires Python 3.9+ and VS 2022."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import urllib.request
import zipfile

ROOT = Path(__file__).resolve().parent
PROJECT = ROOT / "GLREFACTOR"
EXE = ROOT / "x64/Release/GraphicsEngine.exe"
PACKAGES = {
    "glfw.zip": (
        "https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.bin.WIN64.zip",
        "54efa829400f2a0537f742b2b3bdd74e437bb4f2f048e4b7d3c5557d11a611e6",
    ),
    "glm.zip": (
        "https://codeload.github.com/g-truc/glm/zip/refs/tags/0.9.9.8",
        "4605259c22feadf35388c027f07b345ad3aa3b12631a5a316347f7566c6f1839",
    ),
    "glad.zip": (
        "https://codeload.github.com/Dav1dde/glad/zip/refs/tags/v0.1.36",
        "3b407840e2c3ab7896486fe7d2f0324f83f01f943b1b723e79ae4e775e63322b",
    ),
    "stb_image.h": (
        "https://raw.githubusercontent.com/nothings/stb/21866938dc8288aec83f31bb02e655a0d3847cd7/stb_image.h",
        "dfc2aadda6295f67f677587773f25e5bf8c8ad427ed0db7c518525c91e72e020",
    ),
}


def msbuild():
    locator = Path(os.environ["ProgramFiles(x86)"]) / "Microsoft Visual Studio/Installer/vswhere.exe"
    if locator.exists():
        result = subprocess.check_output([
            str(locator), "-latest", "-products", "*", "-version", "[17.0,18.0)",
            "-requires", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
            "-find", r"MSBuild\Current\Bin\MSBuild.exe", "-utf8",
        ], encoding="utf-8-sig").strip()
        if result:
            return result.splitlines()[0]
    sys.exit("Install Visual Studio 2022 or Build Tools with Desktop development with C++ and the Windows SDK.")


def fetch(tmp, name):
    url, expected = PACKAGES[name]
    archive = tmp / name
    print("Downloading", name, flush=True)
    with urllib.request.urlopen(url, timeout=60) as response:
        data = response.read()
    if hashlib.sha256(data).hexdigest() != expected:
        sys.exit(f"SHA-256 mismatch for {name}. Check the upstream release before retrying.")
    archive.write_bytes(data)
    if name.endswith(".zip"):
        with zipfile.ZipFile(archive) as package:
            package.extractall(tmp)


def prepare(tmp):
    include = PROJECT / "include"
    lib = PROJECT / "lib"
    if not (include / "GLFW/glfw3.h").exists() or not (lib / "glfw3.lib").exists():
        fetch(tmp, "glfw.zip")
        glfw = tmp / "glfw-3.4.bin.WIN64"
        shutil.copytree(glfw / "include/GLFW", include / "GLFW", dirs_exist_ok=True)
        lib.mkdir(exist_ok=True)
        shutil.copy2(glfw / "lib-vc2022/glfw3.lib", lib / "glfw3.lib")
    if not (include / "GLM/glm.hpp").exists():
        fetch(tmp, "glm.zip")
        shutil.copytree(tmp / "glm-0.9.9.8/glm", include / "GLM", dirs_exist_ok=True)
    if not (include / "STBI/stb_image.h").exists():
        fetch(tmp, "stb_image.h")
        (include / "STBI").mkdir(parents=True, exist_ok=True)
        shutil.copy2(tmp / "stb_image.h", include / "STBI/stb_image.h")
    if not all((include / path).exists() for path in ("glad/glad.h", "glad/glad.c", "KHR/khrplatform.h")):
        fetch(tmp, "glad.zip")
        generated = tmp / "generated"
        # Use the bundled OpenGL specification and the Python standard library.
        subprocess.run([
            sys.executable, "-E", "-X", "utf8", "-S", "-m", "glad",
            "--profile", "core", "--api", "gl=4.6", "--generator", "c",
            "--extensions=", "--out-path", str(generated), "--reproducible",
        ], cwd=tmp / "glad-0.1.36", check=True)
        shutil.copytree(generated / "include", include, dirs_exist_ok=True)
        shutil.copy2(generated / "src/glad.c", include / "glad/glad.c")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", action="store_true", help="Launch the engine after building")
    args = parser.parse_args()
    if os.name != "nt":
        sys.exit("This build targets Windows x64.")
    tool = msbuild()
    with tempfile.TemporaryDirectory() as temp:
        prepare(Path(temp))
    subprocess.run([tool, "GLREFACTOR.sln", "/m", "/p:Configuration=Release",
                    "/p:Platform=x64", "/v:minimal", "/nologo"], cwd=ROOT, check=True)
    if not EXE.is_file():
        sys.exit(f"Build completed but {EXE} was not found.")
    print(f"Built {EXE}", flush=True)
    if args.run:
        subprocess.run([str(EXE)], cwd=PROJECT, check=True)


if __name__ == "__main__":
    try:
        main()
    except (OSError, subprocess.CalledProcessError, zipfile.BadZipFile) as error:
        sys.exit(f"Build or launch failed: {error}")

