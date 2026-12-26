import ctypes, struct, sys

lib = ctypes.CDLL('libzstd.so.1')
lib.ZSTD_decompress.restype = ctypes.c_size_t
lib.ZSTD_decompress.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_size_t]
lib.ZSTD_isError.restype = ctypes.c_uint
lib.ZSTD_isError.argtypes = [ctypes.c_size_t]
lib.ZSTD_getFrameContentSize.restype = ctypes.c_ulonglong
lib.ZSTD_getFrameContentSize.argtypes = [ctypes.c_void_p, ctypes.c_size_t]


def zstd_decompress(data):
    src = ctypes.create_string_buffer(data, len(data))
    size = lib.ZSTD_getFrameContentSize(src, len(data))
    if size in (2**64 - 1, 2**64 - 2) or size > 1 << 31:
        size = len(data) * 64 + (1 << 20)
    dst = ctypes.create_string_buffer(size)
    got = lib.ZSTD_decompress(dst, size, src, len(data))
    if lib.ZSTD_isError(got):
        raise RuntimeError(f'zstd decompress error {got}')
    return dst.raw[:got]


def parse(path):
    d = open(path, 'rb').read()
    magic, ver, gid = struct.unpack_from('<8sI9s', d, 0)
    assert magic == b'PPSSPPGE', magic
    off = 24
    cmdcount, pushsize = struct.unpack_from('<II', d, off); off += 8
    (cs1,) = struct.unpack_from('<I', d, off); off += 4
    cmds = zstd_decompress(d[off:off + cs1]); off += cs1
    (cs2,) = struct.unpack_from('<I', d, off); off += 4
    pushbuf = zstd_decompress(d[off:off + cs2])
    assert len(cmds) == cmdcount * 9, (len(cmds), cmdcount)
    assert len(pushbuf) == pushsize, (len(pushbuf), pushsize)
    out = []
    for i in range(cmdcount):
        t, sz, ptr = struct.unpack_from('<BII', cmds, i * 9)
        out.append((t, pushbuf[ptr:ptr + sz], ptr, sz))
    return {'version': ver, 'game': gid, 'commands': out, 'pushbuf': pushbuf}


if __name__ == '__main__':
    x = parse(sys.argv[1])
    print('version', x['version'], 'game', x['game'], 'cmds', len(x['commands']), 'pushbuf', len(x['pushbuf']))
    from collections import Counter
    c = Counter(t for t, _, _, _ in x['commands'])
    print('types', dict(sorted(c.items())))
    for i, (t, b, ptr, sz) in enumerate(x['commands'][:40]):
        print(i, hex(t), sz, b[:24].hex())
