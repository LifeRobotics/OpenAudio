# Lets the pc_tests environment use the compiler that PlatformIO downloads, so
# that nothing else has to be installed. Windows only: on other systems, remove
# platform_packages and extra_scripts from pc_tests, to use the system's compiler.
import os

Import("env")

toolchain = env.PioPlatform().get_package_dir("toolchain-gccmingw32")
if toolchain:
    env.PrependENVPath("PATH", os.path.join(toolchain, "bin"))
    # Include the compiler's libraries, so that the tests run without its DLLs.
    env.Append(LINKFLAGS=["-static"])
