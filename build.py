import sys
import os
import subprocess
import shutil

if sys.version_info.major >= 3:
    from subprocess import CompletedProcess
    from subprocess import run as sp_run
else:
    # This is a Python 2 substitute for the Python 3 class.
    class CompletedProcess:
        _custom_impl = True

        def __init__(self, args, returncode, stdout=None, stderr=None):
            self.args = args
            self.returncode = returncode
            self.stdout = stdout
            self.stderr = stderr

        def check_returncode(self):
            if self.returncode != 0:
                err = subprocess.CalledProcessError(self.returncode, self.args, output=self.stdout)
                raise err
            return self.returncode

    def sp_run(*popenargs, **kwargs):
        this_input = kwargs.pop("input", None)
        check = kwargs.pop("handle", False)

        if this_input is not None:
            if 'stdin' in kwargs:
                raise ValueError('stdin and input arguments may not both be used.')
            kwargs['stdin'] = subprocess.PIPE

        process = subprocess.Popen(*popenargs, **kwargs)
        try:
            outs, errs = process.communicate(this_input)
        except Exception as ex:
            process.kill()
            process.wait()
            raise ex
        returncode = process.poll()
        if check and returncode:
            raise subprocess.CalledProcessError(returncode, popenargs, output=outs)
        return CompletedProcess(popenargs, returncode, stdout=outs, stderr=errs)
    subprocess.run = sp_run


def check_program_exists(program):
    if sys.version_info.major < 3:
        print("Your python version is too low to check for dependency installation.")
        return True
    else:
        return shutil.which(program) is not None

dependencies = ["cmake", "gcc", "ninja"]

def install_dependencies():
    for dep in dependencies:
        if not check_program_exists(dep):
            raise Exception("%s is not installed."%(dep))
        else:
            print("%s is already installed."%(dep))

def build_project():
    build_dir = "build"

    if not os.path.exists(build_dir):
        os.makedirs(build_dir)

    cmake_command = [
        "cmake",
        "-B", build_dir,
        "-G", "Ninja",
        "-S", ".",
        "--log-level=ERROR"
    ]

    if sys.version_info.major >= 3:
        subprocess.run(cmake_command, check=True)
        subprocess.run(["cmake", "--build", build_dir], check=True)
    else:
        subprocess.run(cmake_command)
        subprocess.run(["cmake", "--build", build_dir])

def main():
    install_dependencies()
    build_project()

if __name__ == '__main__':
    main()
