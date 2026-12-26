project = "myapp"
version = "1.2.3"
cc = "gcc"
cflags = "-Wall -Wextra -O2"
ldflags = "-lm"

src_main = "src/main.c"
src_util = "src/util.c"
src_parser = "src/parser.c"
src_lexer = "some value"

inc_dir = "include"
build_dir = "build"
bin_name = "myapp"

debug = False
verbose = True
clean_build = False

if clean_build:
    app = exe(name="rm_rf")

if verbose:
    i = 10

c1 = exe(name="compile")
c2 = exe(name="compile")
c3 = exe(name="compile")
c4 = exe(name="compile")

if debug:
    use = True
else:
    use = False

if verbose:
    success = True

link = exe(name="link")

if verbose:
    finished = True