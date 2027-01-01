debug = True

if debug:
    cflags=["-g", "-O0"]
else:
    cflags=["-O3"]

app1 = exe(
    cflags=cflags
)