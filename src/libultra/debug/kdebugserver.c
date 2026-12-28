#include "PR/os_internal.h"
#include "PR/rcp.h"
#include "PR/rdb.h"

// not included in final rom, but __osThreadSave is here for some reason
#if BUILD_VERSION != VERSION_D /* 2.0D: defined after the debug buffer (.bss order) */
OSThread __osThreadSave;
#endif

extern OSThread *__osRunningThread;
extern u32 __osRdb_IP6_Empty;

#if BUILD_VERSION == VERSION_D
/* 2.0D: the older RDB debug server (as in SM64's 2.0D sources): 3-byte
   packets of type 2, acknowledged through the cause register's IP6. */

static s32 debugState = 0;
static s32 numChars = 0;
static s32 numCharsToReceive = 0;
static u8 debugBuffer[0x100];
OSThread __osThreadSave;

void u32_to_string(u32 i, u8* str) {
    str[0] = (i >> 0x18) & 0xff;
    str[1] = (i >> 0x10) & 0xff;
    str[2] = (i >> 0x8) & 0xff;
    str[3] = i & 0xff;
}

u32 string_to_u32(u8* str) {
    u32 i;

    i = (str[0] & 0xff) << 0x18;
    i |= (str[1] & 0xff) << 0x10;
    i |= (str[2] & 0xff) << 0x8;
    i |= (str[3] & 0xff);
    return i;
}

void send_packet(u8* s, s32 n) {
    rdbPacket pkt;
    s32 i;

    pkt.type = 2;
    pkt.length = n;
    for (i = 0; i < n; i++) {
        pkt.buf[i] = s[i];
    }
    *(vu32*)RDB_BASE_REG = *(u32*)&pkt;
    while (!(__osGetCause() & CAUSE_IP6)) {
    }
    *(vu32*)RDB_READ_INTR_REG = 0;
}

void send(u8* buff, s32 len) {
    s32 i;
    s32 end;
    s32 rem;

    if (!__osRdbWriteOK) {
        while (!(__osGetCause() & CAUSE_IP6)) {
        }
        *(vu32*)RDB_READ_INTR_REG = 0;
        __osRdbWriteOK = 1;
    }
    rem = len % 3;
    end = len - rem;
    for (i = 0; i < end; i += 3) {
        send_packet(&buff[i], 3);
    }
    if (rem > 0) {
        send_packet(&buff[end], rem);
    }
}

void process_command_memory(void) {
    u32 addr;
    u32 size;

    addr = string_to_u32(&debugBuffer[1]);
    size = string_to_u32(&debugBuffer[5]);
    send((u8*)addr, size);
}

void process_command_register(void) {
    send((u8*)&__osThreadSave.context, sizeof(__OSThreadContext));
}

void kdebugserver(u32 a0) {
    u32 i;
    rdbPacket pkt;

    *(u32*)&pkt = a0;
    for (i = 0; i < pkt.length; i++) {
        debugBuffer[numChars++] = pkt.buf[i];
    }
    numCharsToReceive -= pkt.length;
    switch (debugState) {
        case 0:
            switch (pkt.buf[0]) {
                case 1:
                    debugState = 1;
                    numCharsToReceive = 9 - pkt.length;
                    break;
                case 2:
                    process_command_register();
                    debugState = 0;
                    numChars = 0;
                    numCharsToReceive = 0;
                    break;
                default:
                    debugState = 0;
                    numChars = 0;
                    numCharsToReceive = 0;
                    break;
            }
            break;
        case 1:
            if (numCharsToReceive <= 0) {
                switch (debugBuffer[0]) {
                    case 1:
                        process_command_memory();
                        debugState = 0;
                        numChars = 0;
                        numCharsToReceive = 0;
                        break;
                    default:
                        debugState = 0;
                        numChars = 0;
                        numCharsToReceive = 0;
                        break;
                }
            }
            break;
        default:
            debugState = 0;
            numChars = 0;
            numCharsToReceive = 0;
            break;
    }
}

#elif !defined(_FINALROM)

static u8 buffer[12];
static u32 numChars = 0;

static u32 string_to_u32(u8* s) {
    u32 k;

    k = ((s[0] & 0xFF) << 0x18);
    k |= ((s[1] & 0xFF) << 0x10);
    k |= ((s[2] & 0xFF) << 0x8);
    k |= (s[3] & 0xFF);

    return k;
}

static void send_packet(u8* s, u32 n) {
    rdbPacket packet;
    u32 i;

    packet.type = 0xC;
    packet.length = n;

    for (i = 0; i < n; i++) {
        packet.buf[i] = s[i];
    }
    *(vu32*)RDB_BASE_REG = *(u32*)&packet;
}

static void clear_IP6(void) {
    while (!(__osGetCause() & CAUSE_IP6)) {
        ;
    }
    *(vu32*)RDB_READ_INTR_REG = 0;

    while (__osGetCause() & CAUSE_IP6) {
        ;
    }
}

static void send(u8* s, u32 n) {
    u32 ct;
    u32 i = 0;
    u32 getLastIP6;

    if (!__osRdb_IP6_Empty) {
        clear_IP6();
        getLastIP6 = FALSE;
    } else {
        getLastIP6 = TRUE;
    }
    while (n != 0) {
        ct = (n < 3) ? n : 3;
        send_packet(s + i, ct);
        n -= ct;
        i += ct;
        if (n != 0) {
            clear_IP6();
        }
    }
    if (getLastIP6) {
        clear_IP6();
    }
}

void kdebugserver(rdbPacket packet) {
    u32 i;
    u32 length;
    u8* addr;

    for (i = 0; i < 3; i++) {
        buffer[numChars++] = packet.buf[i];
    }

    if (buffer[0] == 2) {
        send((char*)&__osRunningThread->context, sizeof(__OSThreadContext));
        numChars = 0;
    } else if (numChars >= 9 && buffer[0] == 1) {
        addr = string_to_u32(&buffer[1]);
        length = string_to_u32(&buffer[5]);
        send(addr, length);
        numChars = 0;
    }
}

#endif
