name = "app_1"
sources = ["example"]
includes = ["include"]
cflags = ["-g", "-O0"]

app1 = exe(
    name=name,
    sources=sources,
    includes=includes,
    cflags=cflags,
    build="build"
)