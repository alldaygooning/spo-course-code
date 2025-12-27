import sys

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    it = iter(data)
    m = int(next(it))
    q = int(next(it))
    r = int(next(it))
    mem = {}
    for _ in range(m):
        addr = int(next(it))
        val = int(next(it))
        mem[addr] = val
    def read(addr):
        if addr % 8 != 0:
            return 0
        return mem.get(addr, 0)
    out = []
    for _ in range(q):
        la = int(next(it))
        high = la >> 48
        if high != 0 and high != 0xFFFF:
            out.append("fault")
            continue
        i4 = (la >> 39) & 0x1FF
        i3 = (la >> 30) & 0x1FF
        i2 = (la >> 21) & 0x1FF
        i1 = (la >> 12) & 0x1FF
        off = la & 0xFFF
        entry = read(r + i4 * 8)
        if not (entry & 1):
            out.append("fault")
            continue
        entry = read((entry & 0xFFFFFFFFFFFFF000) + i3 * 8)
        if not (entry & 1):
            out.append("fault")
            continue
        entry = read((entry & 0xFFFFFFFFFFFFF000) + i2 * 8)
        if not (entry & 1):
            out.append("fault")
            continue
        entry = read((entry & 0xFFFFFFFFFFFFF000) + i1 * 8)
        if not (entry & 1):
            out.append("fault")
            continue
        phys = (entry & 0xFFFFFFFFFFFFF000) + off
        out.append(str(phys))
    with open('result.txt', 'w') as f:
        f.write("\n".join(out))

if __name__ == "__main__":
    main()