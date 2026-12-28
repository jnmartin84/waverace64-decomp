/* Pack a file as an MIO0 block, byte for byte as the packer of the original did.
   Packing the unpacked data of all 131 blocks of the ROM gives the blocks back.

   At each place the packer takes the longest earlier copy, the farthest one if several are as long. If the
   place after it has a copy longer by two or more, it writes one plain byte first. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WINDOW 0x1000
#define LONGEST 18

/* length of the longest copy for the data at pos, and how far back it starts */
static int longest(const unsigned char *in, int size, int pos, int *back) {
    int best = 0;
    int limit = size - pos < LONGEST ? size - pos : LONGEST;
    int from;
    int n;

    for (from = pos > WINDOW ? pos - WINDOW : 0; from < pos; from++) {
        for (n = 0; n < limit && in[from + n] == in[pos + n]; n++) {
        }
        if (n > best) {
            best = n;
            *back = pos - from;
        }
    }
    return best;
}

static void put32(unsigned char *p, unsigned v) {
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
}

int main(int argc, char **argv) {
    FILE *f;
    unsigned char *in, *bits, *copies, *plain;
    unsigned char head[16];
    int size, pos = 0, bit = 0, copyBytes = 0, plainBytes = 0, layoutBytes;

    if (argc != 3 || !(f = fopen(argv[1], "rb"))) {
        fprintf(stderr, "usage: mio0 IN OUT\n");
        return 1;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    rewind(f);
    in = malloc(size + 1);
    bits = calloc(size / 8 + 8, 1);
    copies = malloc(size * 2 + 2);
    plain = malloc(size + 1);
    if (fread(in, 1, size, f) != (size_t) size) {
        return 1;
    }
    fclose(f);

    while (pos < size) {
        int back = 0, backNext = 0;
        int length = longest(in, size, pos, &back);

        if (length >= 3) {
            int next = pos + 1 < size ? longest(in, size, pos + 1, &backNext) : 0;

            if (next >= length + 2) {
                bits[bit / 8] |= 0x80 >> bit % 8;
                bit++;
                plain[plainBytes++] = in[pos++];
                length = next;
                back = backNext;
            }
            copies[copyBytes++] = (length - 3) << 4 | (back - 1) >> 8;
            copies[copyBytes++] = back - 1;
            bit++;
            pos += length;
        } else {
            bits[bit / 8] |= 0x80 >> bit % 8;
            bit++;
            plain[plainBytes++] = in[pos++];
        }
    }

    layoutBytes = (bit + 31) / 32 * 4;
    memcpy(head, "MIO0", 4);
    put32(head + 4, size);
    put32(head + 8, 16 + layoutBytes);
    put32(head + 12, 16 + layoutBytes + copyBytes);
    if (!(f = fopen(argv[2], "wb"))) {
        return 1;
    }
    fwrite(head, 1, 16, f);
    fwrite(bits, 1, layoutBytes, f);
    fwrite(copies, 1, copyBytes, f);
    fwrite(plain, 1, plainBytes, f);
    return fclose(f) != 0;
}
