SECTIONS
{
    __romPos = 0;
    header_ROM_START = __romPos;
    header_VRAM = ADDR(.header);
    .header : AT(header_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        header_DATA_START = .;
        build/asm/header.o(.data);
        header_DATA_END = .;
        header_DATA_SIZE = ABSOLUTE(header_DATA_END - header_DATA_START);
    }
    __romPos += SIZEOF(.header);
    header_ROM_END = __romPos;
    header_VRAM_END = .;

    ipl3_ROM_START = __romPos;
    ipl3_VRAM = ADDR(.ipl3);
    .ipl3 : AT(ipl3_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        ipl3_DATA_START = .;
        build/assets/ipl3.o(.data);
        ipl3_DATA_END = .;
        ipl3_DATA_SIZE = ABSOLUTE(ipl3_DATA_END - ipl3_DATA_START);
    }
    __romPos += SIZEOF(.ipl3);
    ipl3_ROM_END = __romPos;
    ipl3_VRAM_END = .;

    entry_ROM_START = __romPos;
    entry_VRAM = ADDR(.entry);
    .entry 0x80046800 : AT(entry_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        entry_TEXT_START = .;
        build/asm/1000.o(.text);
        . = ALIGN(., 16);
        entry_TEXT_END = .;
        entry_TEXT_SIZE = ABSOLUTE(entry_TEXT_END - entry_TEXT_START);
        entry_DATA_START = .;
        build/asm/1000.o(.data);
        . = ALIGN(., 16);
        entry_DATA_END = .;
        entry_DATA_SIZE = ABSOLUTE(entry_DATA_END - entry_DATA_START);
        entry_RODATA_START = .;
        build/asm/1000.o(.rodata);
        . = ALIGN(., 16);
        entry_RODATA_END = .;
        entry_RODATA_SIZE = ABSOLUTE(entry_RODATA_END - entry_RODATA_START);
    }
    entry_bss_VRAM = ADDR(.entry_bss);
    .entry_bss (NOLOAD) : SUBALIGN(16)
    {
        FILL(0x00000000);
        entry_BSS_START = .;
        build/asm/1000.o(.bss);
        . = ALIGN(., 16);
        entry_BSS_END = .;
        entry_BSS_SIZE = ABSOLUTE(entry_BSS_END - entry_BSS_START);
    }
    __romPos += SIZEOF(.entry);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    entry_ROM_END = __romPos;
    entry_VRAM_END = .;

    main_ROM_START = __romPos;
    main_VRAM = ADDR(.main);
    .main entry_VRAM_END : AT(main_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        main_TEXT_START = .;
        build/src/main/1050.o(.text);
        build/src/main/1C70.o(.text);
        build/src/main/2300.o(.text);
        build/src/main/23E0.o(.text);
        build/src/main/5480.o(.text);
        build/src/main/69D0.o(.text);
        build/src/main/BD30.o(.text);
        build/src/main/BF40.o(.text);
        build/src/main/C6C0.o(.text);
        build/src/main/23F40.o(.text);
        build/src/main/24270.o(.text);
        build/src/main/24B00.o(.text);
        build/src/main/2C670.o(.text);
        build/src/main/2FB10.o(.text);
        build/src/main/34D50.o(.text);
        build/src/main/355D0.o(.text);
        build/src/main/39830.o(.text);
        build/src/main/39F00.o(.text);
        build/src/main/3A580.o(.text);
        build/src/main/3AC00.o(.text);
        build/src/main/42670.o(.text);
        build/src/main/436A0.o(.text);
        build/src/main/43DA0.o(.text);
        build/src/main/4C750.o(.text);
        build/src/main/4F850.o(.text);
        build/src/main/52990.o(.text);
        build/src/main/52CD0.o(.text);
        build/src/main/57B40.o(.text);
        build/src/main/68A10.o(.text);
        build/src/main/6EF50.o(.text);
        build/src/main/6F530.o(.text);
        build/src/main/6F5D0.o(.text);
        build/src/main/71AF0.o(.text);
        build/src/main/734B0.o(.text);
        build/src/main/74D80.o(.text);
        build/src/main/76630.o(.text);
        build/src/main/77080.o(.text);
        build/src/main/79B70.o(.text);
        build/src/main/7F440.o(.text);
        build/src/libultra/os/virtualtophysical.o(.text);
        build/src/libultra/os/sendmesg.o(.text);
        build/src/libultra/os/gettime.o(.text);
        build/src/libultra/os/settime.o(.text);
        build/src/libultra/io/viswapbuf.o(.text);
        build/src/libultra/io/contreaddata.o(.text);
        build/src/libultra/os/recvmesg.o(.text);
        build/src/libultra/io/dpgetstat.o(.text);
        build/src/libultra/os/parameters.o(.text);
        build/src/libultra/io/visetmode.o(.text);
        build/src/libultra/io/visetspecial.o(.text);
        build/src/libultra/io/sptaskyield.o(.text);
        build/src/libultra/io/sptask.o(.text);
        build/src/libultra/io/dpsetstat.o(.text);
        build/src/libultra/os/createmesgqueue.o(.text);
        build/src/libultra/os/seteventmesg.o(.text);
        build/src/libultra/io/visetevent.o(.text);
        build/src/libultra/os/createthread.o(.text);
        build/src/libultra/os/startthread.o(.text);
        build/src/libultra/io/sptaskyielded.o(.text);
        build/src/libultra/os/writebackdcacheall.o(.text);
        build/src/libultra/io/vimgr.o(.text);
        build/src/libultra/io/viblack.o(.text);
        build/src/libultra/io/vigetcurrframebuf.o(.text);
        build/src/libultra/io/pimgr.o(.text);
        build/src/libultra/os/setthreadpri.o(.text);
        build/src/libultra/os/initialize.o(.text);
        build/src/libultra/gu/sqrtf.o(.text);
        build/src/libultra/io/controller.o(.text);
        build/src/libultra/gu/ortho.o(.text);
        build/src/libultra/gu/translate.o(.text);
        build/src/libultra/gu/lookatref.o(.text);
        build/src/libultra/gu/lookathil.o(.text);
        build/src/libultra/io/conteeplongread.o(.text);
        build/src/libultra/io/conteeplongwrite.o(.text);
        build/src/libultra/io/conteepprobe.o(.text);
        build/src/libultra/io/pfsisplug.o(.text);
        build/src/libultra/io/pfsinit.o(.text);
        build/src/libultra/io/pfssearchfile.o(.text);
        build/src/libultra/io/pfsfreeblocks.o(.text);
        build/src/libultra/io/pfsreadwritefile.o(.text);
        build/src/libultra/io/pfsallocatefile.o(.text);
        build/src/libultra/io/pfsdeletefile.o(.text);
        build/src/libultra/os/physicaltovirtual.o(.text);
        build/src/libultra/io/pfsnumfiles.o(.text);
        build/src/libultra/io/pfsfilestate.o(.text);
        build/src/libultra/libc/sprintf.o(.text);
        build/src/libultra/os/invaldcache.o(.text);
        build/src/libultra/io/pidma.o(.text);
        build/src/libultra/os/invalicache.o(.text);
        build/src/libultra/libc/bzero.o(.text);
        build/src/libultra/io/aisetfreq.o(.text);
        build/src/libultra/audio/bnkf.o(.text);
        build/src/libultra/io/aigetlen.o(.text);
        build/src/libultra/io/aisetnextbuf.o(.text);
        build/src/libultra/os/probetlb.o(.text);
        build/src/libultra/os/interrupt.o(.text);
        build/src/libultra/os/thread.o(.text);
        build/src/libultra/os/exceptasm.o(.text);
        build/src/libultra/os/getcount.o(.text);
        build/src/libultra/os/timerintr.o(.text);
        build/src/libultra/io/vi.o(.text);
        build/src/libultra/io/siacs.o(.text);
        build/src/libultra/io/sirawdma.o(.text);
        build/src/libultra/io/spsetstat.o(.text);
        build/src/libultra/libc/bcopy.o(.text);
        build/src/libultra/os/writebackdcache.o(.text);
        build/src/libultra/io/spsetpc.o(.text);
        build/src/libultra/io/sprawdma.o(.text);
        build/src/libultra/io/sp.o(.text);
        build/src/libultra/io/spgetstat.o(.text);
        build/src/libultra/os/getthreadpri.o(.text);
        build/src/libultra/io/vigetcurrcontext.o(.text);
        build/src/libultra/io/viswapcontext.o(.text);
        build/src/libultra/io/piacs.o(.text);
        build/src/libultra/io/pirawdma.o(.text);
        build/src/libultra/io/devmgr.o(.text);
        build/src/libultra/os/setsr.o(.text);
        build/src/libultra/os/getsr.o(.text);
        build/src/libultra/os/setfpccsr.o(.text);
        build/src/libultra/io/sirawread.o(.text);
        build/src/libultra/io/sirawwrite.o(.text);
        build/src/libultra/os/maptlbrdb.o(.text);
        build/src/libultra/io/pirawread.o(.text);
        build/src/libultra/libc/ll.o(.text);
        build/src/libultra/os/settimer.o(.text);
        build/src/libultra/gu/mtxutil.o(.text);
        build/src/libultra/io/conteepread.o(.text);
        build/src/libultra/io/conteepwrite.o(.text);
        build/src/libultra/io/contpfs.o(.text);
        build/src/libultra/io/pfschecker.o(.text);
        build/src/libultra/io/contramread.o(.text);
        build/src/libultra/io/contramwrite.o(.text);
        build/src/libultra/libc/xprintf.o(.text);
        build/src/libultra/libc/string.o(.text);
        build/src/libultra/os/jammesg.o(.text);
        build/src/libultra/io/pigetcmdq.o(.text);
        build/src/libultra/io/ai.o(.text);
        build/src/libultra/debug/kdebugserver.o(.text);
        build/src/libultra/os/syncputchars.o(.text);
        build/src/libultra/os/setintmask.o(.text);
        build/src/libultra/os/destroythread.o(.text);
        build/src/libultra/os/setcompare.o(.text);
        build/src/libultra/io/si.o(.text);
        build/src/libultra/io/crc.o(.text);
        build/src/libultra/libc/xlitob.o(.text);
        build/src/libultra/libc/xldtob.o(.text);
        build/src/libultra/os/getcause.o(.text);
        build/src/libultra/os/atomic.o(.text);
        build/src/libultra/libc/ldiv.o(.text);
        build/asm/data/rspboot_text.o(.text);
        build/asm/data/gspFast3D_text.o(.text);
        build/asm/data/aspMain_text.o(.text);
        . = ALIGN(., 16);
        main_TEXT_END = .;
        main_TEXT_SIZE = ABSOLUTE(main_TEXT_END - main_TEXT_START);
        main_DATA_START = .;
        build/src/main/1050.o(.data);
        build/src/main/1C70.o(.data);
        build/src/main/2300.o(.data);
        build/src/main/23E0.o(.data);
        build/src/main/5480.o(.data);
        build/src/main/69D0.o(.data);
        build/src/main/BD30.o(.data);
        build/src/main/BF40.o(.data);
        build/src/main/C6C0.o(.data);
        build/src/main/23F40.o(.data);
        build/src/main/24270.o(.data);
        build/src/main/24B00.o(.data);
        build/src/main/2C670.o(.data);
        build/src/main/2FB10.o(.data);
        build/src/main/34D50.o(.data);
        build/src/main/355D0.o(.data);
        build/src/main/39830.o(.data);
        build/src/main/39F00.o(.data);
        build/src/main/92F40.o(.data);
        build/src/main/93380.o(.data);
        build/src/main/936F0.o(.data);
        build/src/main/93A80.o(.data);
        build/src/main/93AF0.o(.data);
        build/src/main/3A580.o(.data);
        build/src/main/3AC00.o(.data);
        build/src/main/42670.o(.data);
        build/src/main/436A0.o(.data);
        build/src/main/43DA0.o(.data);
        build/src/main/4C750.o(.data);
        build/src/main/4F850.o(.data);
        build/src/main/52990.o(.data);
        build/src/main/52CD0.o(.data);
        build/src/main/57B40.o(.data);
        build/src/main/68A10.o(.data);
        build/src/main/6EF50.o(.data);
        build/src/main/6F530.o(.data);
        build/src/main/6F5D0.o(.data);
        build/src/main/71AF0.o(.data);
        build/src/main/734B0.o(.data);
        build/src/main/74D80.o(.data);
        build/src/main/76630.o(.data);
        build/src/main/77080.o(.data);
        build/src/main/79B70.o(.data);
        build/src/main/7F440.o(.data);
        build/src/libultra/os/virtualtophysical.o(.data);
        build/src/libultra/os/sendmesg.o(.data);
        build/src/libultra/os/gettime.o(.data);
        build/src/libultra/os/settime.o(.data);
        build/src/libultra/io/viswapbuf.o(.data);
        build/src/libultra/io/contreaddata.o(.data);
        build/src/libultra/os/recvmesg.o(.data);
        build/src/libultra/io/dpgetstat.o(.data);
        build/src/libultra/os/parameters.o(.data);
        build/src/libultra/io/visetmode.o(.data);
        build/src/libultra/io/visetspecial.o(.data);
        build/src/libultra/io/sptaskyield.o(.data);
        build/src/libultra/io/sptask.o(.data);
        build/src/libultra/io/dpsetstat.o(.data);
        build/src/libultra/os/createmesgqueue.o(.data);
        build/src/libultra/os/seteventmesg.o(.data);
        build/src/libultra/io/visetevent.o(.data);
        build/src/libultra/os/createthread.o(.data);
        build/src/libultra/os/startthread.o(.data);
        build/src/libultra/io/sptaskyielded.o(.data);
        build/src/libultra/os/writebackdcacheall.o(.data);
        build/src/libultra/io/vitbl.o(.data);
        build/src/libultra/io/vimgr.o(.data);
        build/src/libultra/io/viblack.o(.data);
        build/src/libultra/io/vigetcurrframebuf.o(.data);
        build/src/libultra/io/pimgr.o(.data);
        build/src/libultra/os/setthreadpri.o(.data);
        build/src/libultra/os/initialize.o(.data);
        build/src/libultra/gu/sqrtf.o(.data);
        build/src/libultra/io/controller.o(.data);
        build/src/libultra/gu/ortho.o(.data);
        build/src/libultra/gu/translate.o(.data);
        build/src/libultra/gu/lookatref.o(.data);
        build/src/libultra/gu/lookathil.o(.data);
        build/src/libultra/io/conteeplongread.o(.data);
        build/src/libultra/io/conteeplongwrite.o(.data);
        build/src/libultra/io/conteepprobe.o(.data);
        build/src/libultra/io/pfsisplug.o(.data);
        build/src/libultra/io/pfsinit.o(.data);
        build/src/libultra/io/pfssearchfile.o(.data);
        build/src/libultra/io/pfsfreeblocks.o(.data);
        build/src/libultra/io/pfsreadwritefile.o(.data);
        build/src/libultra/io/pfsallocatefile.o(.data);
        build/src/libultra/io/pfsdeletefile.o(.data);
        build/src/libultra/os/physicaltovirtual.o(.data);
        build/src/libultra/io/pfsnumfiles.o(.data);
        build/src/libultra/io/pfsfilestate.o(.data);
        build/src/libultra/libc/sprintf.o(.data);
        build/src/libultra/os/invaldcache.o(.data);
        build/src/libultra/io/pidma.o(.data);
        build/src/libultra/os/invalicache.o(.data);
        build/src/libultra/libc/bzero.o(.data);
        build/src/libultra/io/aisetfreq.o(.data);
        build/src/libultra/audio/bnkf.o(.data);
        build/src/libultra/io/aigetlen.o(.data);
        build/src/libultra/io/aisetnextbuf.o(.data);
        build/src/libultra/os/probetlb.o(.data);
        build/src/libultra/os/interrupt.o(.data);
        build/src/libultra/os/thread.o(.data);
        build/src/libultra/os/exceptasm.o(.data);
        build/src/libultra/os/getcount.o(.data);
        build/src/libultra/os/timerintr.o(.data);
        build/src/libultra/io/vi.o(.data);
        build/src/libultra/io/siacs.o(.data);
        build/src/libultra/io/sirawdma.o(.data);
        build/src/libultra/io/spsetstat.o(.data);
        build/src/libultra/libc/bcopy.o(.data);
        build/src/libultra/os/writebackdcache.o(.data);
        build/src/libultra/io/spsetpc.o(.data);
        build/src/libultra/io/sprawdma.o(.data);
        build/src/libultra/io/sp.o(.data);
        build/src/libultra/io/spgetstat.o(.data);
        build/src/libultra/os/getthreadpri.o(.data);
        build/src/libultra/io/vigetcurrcontext.o(.data);
        build/src/libultra/io/viswapcontext.o(.data);
        build/src/libultra/io/piacs.o(.data);
        build/src/libultra/io/pirawdma.o(.data);
        build/src/libultra/io/devmgr.o(.data);
        build/src/libultra/os/setsr.o(.data);
        build/src/libultra/os/getsr.o(.data);
        build/src/libultra/os/setfpccsr.o(.data);
        build/src/libultra/io/sirawread.o(.data);
        build/src/libultra/io/sirawwrite.o(.data);
        build/src/libultra/os/maptlbrdb.o(.data);
        build/src/libultra/io/pirawread.o(.data);
        build/src/libultra/libc/ll.o(.data);
        build/src/libultra/os/settimer.o(.data);
        build/src/libultra/gu/mtxutil.o(.data);
        build/src/libultra/io/conteepread.o(.data);
        build/src/libultra/io/conteepwrite.o(.data);
        build/src/libultra/io/contpfs.o(.data);
        build/src/libultra/io/pfschecker.o(.data);
        build/src/libultra/io/contramread.o(.data);
        build/src/libultra/io/contramwrite.o(.data);
        build/src/libultra/libc/xprintf.o(.data);
        build/src/libultra/libc/string.o(.data);
        build/src/libultra/os/jammesg.o(.data);
        build/src/libultra/io/pigetcmdq.o(.data);
        build/src/libultra/io/ai.o(.data);
        build/src/libultra/debug/kdebugserver.o(.data);
        build/src/libultra/os/syncputchars.o(.data);
        build/src/libultra/os/setintmask.o(.data);
        build/src/libultra/os/destroythread.o(.data);
        build/src/libultra/os/setcompare.o(.data);
        build/src/libultra/io/si.o(.data);
        build/src/libultra/io/crc.o(.data);
        build/src/libultra/vimodes/vimodentsclan1.o(.data);
        build/src/libultra/vimodes/vimodempallan1.o(.data);
        build/src/libultra/libc/xlitob.o(.data);
        build/src/libultra/libc/xldtob.o(.data);
        build/src/libultra/os/getcause.o(.data);
        build/src/libultra/os/atomic.o(.data);
        build/src/libultra/libc/ldiv.o(.data);
        build/asm/data/rspboot_text.o(.data);
        build/asm/data/gspFast3D_text.o(.data);
        build/asm/data/aspMain_text.o(.data);
        . = ALIGN(., 16);
        main_DATA_END = .;
        main_DATA_SIZE = ABSOLUTE(main_DATA_END - main_DATA_START);
        main_RODATA_START = .;
        build/src/main/1050.o(.rodata);
        build/src/main/1C70.o(.rodata);
        build/src/main/2300.o(.rodata);
        build/src/main/23E0.o(.rodata);
        build/src/main/5480.o(.rodata);
        build/src/main/69D0.o(.rodata);
        build/src/main/BD30.o(.rodata);
        build/src/main/BF40.o(.rodata);
        build/src/main/C6C0.o(.rodata);
        build/src/main/23F40.o(.rodata);
        build/src/main/24270.o(.rodata);
        build/src/main/24B00.o(.rodata);
        build/src/main/2C670.o(.rodata);
        build/src/main/2FB10.o(.rodata);
        build/src/main/34D50.o(.rodata);
        build/src/main/355D0.o(.rodata);
        build/src/main/39830.o(.rodata);
        build/src/main/39F00.o(.rodata);
        build/src/main/3A580.o(.rodata);
        build/src/main/3AC00.o(.rodata);
        build/src/main/42670.o(.rodata);
        build/src/main/436A0.o(.rodata);
        build/src/main/43DA0.o(.rodata);
        build/src/main/4C750.o(.rodata);
        build/src/main/4F850.o(.rodata);
        build/src/main/52990.o(.rodata);
        build/src/main/52CD0.o(.rodata);
        build/src/main/57B40.o(.rodata);
        build/src/main/68A10.o(.rodata);
        build/src/main/6EF50.o(.rodata);
        build/src/main/6F530.o(.rodata);
        build/src/main/6F5D0.o(.rodata);
        build/src/main/71AF0.o(.rodata);
        build/src/main/734B0.o(.rodata);
        build/src/main/74D80.o(.rodata);
        build/src/main/76630.o(.rodata);
        build/src/main/77080.o(.rodata);
        build/src/main/79B70.o(.rodata);
        build/src/main/7F440.o(.rodata);
        build/src/libultra/os/virtualtophysical.o(.rodata);
        build/src/libultra/os/sendmesg.o(.rodata);
        build/src/libultra/os/gettime.o(.rodata);
        build/src/libultra/os/settime.o(.rodata);
        build/src/libultra/io/viswapbuf.o(.rodata);
        build/src/libultra/io/contreaddata.o(.rodata);
        build/src/libultra/os/recvmesg.o(.rodata);
        build/src/libultra/io/dpgetstat.o(.rodata);
        build/src/libultra/os/parameters.o(.rodata);
        build/src/libultra/io/visetmode.o(.rodata);
        build/src/libultra/io/visetspecial.o(.rodata);
        build/src/libultra/io/sptaskyield.o(.rodata);
        build/src/libultra/io/sptask.o(.rodata);
        build/src/libultra/io/dpsetstat.o(.rodata);
        build/src/libultra/os/createmesgqueue.o(.rodata);
        build/src/libultra/os/seteventmesg.o(.rodata);
        build/src/libultra/io/visetevent.o(.rodata);
        build/src/libultra/os/createthread.o(.rodata);
        build/src/libultra/os/startthread.o(.rodata);
        build/src/libultra/io/sptaskyielded.o(.rodata);
        build/src/libultra/os/writebackdcacheall.o(.rodata);
        build/src/libultra/io/vimgr.o(.rodata);
        build/src/libultra/io/viblack.o(.rodata);
        build/src/libultra/io/vigetcurrframebuf.o(.rodata);
        build/src/libultra/io/pimgr.o(.rodata);
        build/src/libultra/os/setthreadpri.o(.rodata);
        build/src/libultra/os/initialize.o(.rodata);
        build/src/libultra/gu/sqrtf.o(.rodata);
        build/src/libultra/io/controller.o(.rodata);
        build/src/libultra/gu/ortho.o(.rodata);
        build/src/libultra/gu/translate.o(.rodata);
        build/src/libultra/gu/lookatref.o(.rodata);
        build/src/libultra/gu/lookathil.o(.rodata);
        build/src/libultra/io/conteeplongread.o(.rodata);
        build/src/libultra/io/conteeplongwrite.o(.rodata);
        build/src/libultra/io/conteepprobe.o(.rodata);
        build/src/libultra/io/pfsisplug.o(.rodata);
        build/src/libultra/io/pfsinit.o(.rodata);
        build/src/libultra/io/pfssearchfile.o(.rodata);
        build/src/libultra/io/pfsfreeblocks.o(.rodata);
        build/src/libultra/io/pfsreadwritefile.o(.rodata);
        build/src/libultra/io/pfsallocatefile.o(.rodata);
        build/src/libultra/io/pfsdeletefile.o(.rodata);
        build/src/libultra/os/physicaltovirtual.o(.rodata);
        build/src/libultra/io/pfsnumfiles.o(.rodata);
        build/src/libultra/io/pfsfilestate.o(.rodata);
        build/src/libultra/libc/sprintf.o(.rodata);
        build/src/libultra/os/invaldcache.o(.rodata);
        build/src/libultra/io/pidma.o(.rodata);
        build/src/libultra/os/invalicache.o(.rodata);
        build/src/libultra/libc/bzero.o(.rodata);
        build/src/libultra/io/aisetfreq.o(.rodata);
        build/src/libultra/audio/bnkf.o(.rodata);
        build/src/libultra/io/aigetlen.o(.rodata);
        build/src/libultra/io/aisetnextbuf.o(.rodata);
        build/src/libultra/os/probetlb.o(.rodata);
        build/src/libultra/os/interrupt.o(.rodata);
        build/src/libultra/os/thread.o(.rodata);
        build/src/libultra/os/exceptasm.o(.rodata);
        build/src/libultra/os/getcount.o(.rodata);
        build/src/libultra/os/timerintr.o(.rodata);
        build/src/libultra/io/vi.o(.rodata);
        build/src/libultra/io/siacs.o(.rodata);
        build/src/libultra/io/sirawdma.o(.rodata);
        build/src/libultra/io/spsetstat.o(.rodata);
        build/src/libultra/libc/bcopy.o(.rodata);
        build/src/libultra/os/writebackdcache.o(.rodata);
        build/src/libultra/io/spsetpc.o(.rodata);
        build/src/libultra/io/sprawdma.o(.rodata);
        build/src/libultra/io/sp.o(.rodata);
        build/src/libultra/io/spgetstat.o(.rodata);
        build/src/libultra/os/getthreadpri.o(.rodata);
        build/src/libultra/io/vigetcurrcontext.o(.rodata);
        build/src/libultra/io/viswapcontext.o(.rodata);
        build/src/libultra/io/piacs.o(.rodata);
        build/src/libultra/io/pirawdma.o(.rodata);
        build/src/libultra/io/devmgr.o(.rodata);
        build/src/libultra/os/setsr.o(.rodata);
        build/src/libultra/os/getsr.o(.rodata);
        build/src/libultra/os/setfpccsr.o(.rodata);
        build/src/libultra/io/sirawread.o(.rodata);
        build/src/libultra/io/sirawwrite.o(.rodata);
        build/src/libultra/os/maptlbrdb.o(.rodata);
        build/src/libultra/io/pirawread.o(.rodata);
        build/src/libultra/libc/ll.o(.rodata);
        build/src/libultra/os/settimer.o(.rodata);
        build/src/libultra/gu/mtxutil.o(.rodata);
        build/src/libultra/io/conteepread.o(.rodata);
        build/src/libultra/io/conteepwrite.o(.rodata);
        build/src/libultra/io/contpfs.o(.rodata);
        build/src/libultra/io/pfschecker.o(.rodata);
        build/src/libultra/io/contramread.o(.rodata);
        build/src/libultra/io/contramwrite.o(.rodata);
        build/src/libultra/libc/xprintf.o(.rodata);
        build/src/libultra/libc/string.o(.rodata);
        build/src/libultra/os/jammesg.o(.rodata);
        build/src/libultra/io/pigetcmdq.o(.rodata);
        build/src/libultra/io/ai.o(.rodata);
        build/src/libultra/debug/kdebugserver.o(.rodata);
        build/src/libultra/os/syncputchars.o(.rodata);
        build/src/libultra/os/setintmask.o(.rodata);
        build/src/libultra/os/destroythread.o(.rodata);
        build/src/libultra/os/setcompare.o(.rodata);
        build/src/libultra/io/si.o(.rodata);
        build/src/libultra/io/crc.o(.rodata);
        build/src/libultra/libc/xlitob.o(.rodata);
        build/src/libultra/libc/xldtob.o(.rodata);
        build/src/libultra/os/getcause.o(.rodata);
        build/src/libultra/os/atomic.o(.rodata);
        build/src/libultra/libc/ldiv.o(.rodata);
        build/asm/data/rspboot_text.o(.rodata);
        build/asm/data/gspFast3D_text.o(.rodata);
        build/asm/data/aspMain_text.o(.rodata);
        build/src/main/A7030.o(.data);
        build/src/main/A8470.o(.data);
        build/asm/data/gspFast3D_data.o(.rodata);
        build/asm/data/aspMain_data.o(.rodata);
        . = ALIGN(., 16);
        main_RODATA_END = .;
        main_RODATA_SIZE = ABSOLUTE(main_RODATA_END - main_RODATA_START);
    }
    main_bss_VRAM = ADDR(.main_bss);
    .main_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        main_BSS_START = .;
        build/src/main/1050.o(.bss);
        build/src/main/1C70.o(.bss);
        build/src/main/2300.o(.bss);
        build/src/main/23E0.o(.bss);
        build/src/main/5480.o(.bss);
        build/src/main/69D0.o(.bss);
        build/src/main/BD30.o(.bss);
        build/src/main/BF40.o(.bss);
        build/src/main/C6C0.o(.bss);
        build/src/main/23F40.o(.bss);
        build/src/main/24270.o(.bss);
        build/src/main/24B00.o(.bss);
        build/src/main/2C670.o(.bss);
        build/src/main/2FB10.o(.bss);
        build/src/main/34D50.o(.bss);
        build/src/main/355D0.o(.bss);
        build/src/main/39830.o(.bss);
        build/src/main/39F00.o(.bss);
        build/src/main/3A580.o(.bss);
        build/src/main/3AC00.o(.bss);
        build/src/main/42670.o(.bss);
        build/src/main/436A0.o(.bss);
        build/src/main/43DA0.o(.bss);
        build/src/main/4C750.o(.bss);
        build/src/main/4F850.o(.bss);
        build/src/main/52990.o(.bss);
        build/src/main/52CD0.o(.bss);
        build/src/main/57B40.o(.bss);
        build/src/main/68A10.o(.bss);
        build/src/main/6EF50.o(.bss);
        build/src/main/6F530.o(.bss);
        build/src/main/6F5D0.o(.bss);
        build/src/main/71AF0.o(.bss);
        build/src/main/734B0.o(.bss);
        build/src/main/74D80.o(.bss);
        build/src/main/76630.o(.bss);
        build/src/main/77080.o(.bss);
        build/src/main/79B70.o(.bss);
        build/src/main/7F440.o(.bss);
        build/src/libultra/os/virtualtophysical.o(.bss);
        build/src/libultra/os/sendmesg.o(.bss);
        build/src/libultra/os/gettime.o(.bss);
        build/src/libultra/os/settime.o(.bss);
        build/src/libultra/io/viswapbuf.o(.bss);
        build/src/libultra/io/contreaddata.o(.bss);
        build/src/libultra/os/recvmesg.o(.bss);
        build/src/libultra/io/dpgetstat.o(.bss);
        build/src/libultra/os/parameters.o(.bss);
        build/src/libultra/io/visetmode.o(.bss);
        build/src/libultra/io/visetspecial.o(.bss);
        build/src/libultra/io/sptaskyield.o(.bss);
        build/src/libultra/io/sptask.o(.bss);
        build/src/libultra/io/dpsetstat.o(.bss);
        build/src/libultra/os/createmesgqueue.o(.bss);
        build/src/libultra/os/seteventmesg.o(.bss);
        build/src/libultra/io/visetevent.o(.bss);
        build/src/libultra/os/createthread.o(.bss);
        build/src/libultra/os/startthread.o(.bss);
        build/src/libultra/io/sptaskyielded.o(.bss);
        build/src/libultra/os/writebackdcacheall.o(.bss);
        build/src/libultra/io/vimgr.o(.bss);
        build/src/libultra/io/viblack.o(.bss);
        build/src/libultra/io/vigetcurrframebuf.o(.bss);
        build/src/libultra/io/pimgr.o(.bss);
        build/src/libultra/os/setthreadpri.o(.bss);
        build/src/libultra/os/initialize.o(.bss);
        build/src/libultra/gu/sqrtf.o(.bss);
        build/src/libultra/io/controller.o(.bss);
        build/src/libultra/gu/ortho.o(.bss);
        build/src/libultra/gu/translate.o(.bss);
        build/src/libultra/gu/lookatref.o(.bss);
        build/src/libultra/gu/lookathil.o(.bss);
        build/src/libultra/io/conteeplongread.o(.bss);
        build/src/libultra/io/conteeplongwrite.o(.bss);
        build/src/libultra/io/conteepprobe.o(.bss);
        build/src/libultra/io/pfsisplug.o(.bss);
        build/src/libultra/io/pfsinit.o(.bss);
        build/src/libultra/io/pfssearchfile.o(.bss);
        build/src/libultra/io/pfsfreeblocks.o(.bss);
        build/src/libultra/io/pfsreadwritefile.o(.bss);
        build/src/libultra/io/pfsallocatefile.o(.bss);
        build/src/libultra/io/pfsdeletefile.o(.bss);
        build/src/libultra/os/physicaltovirtual.o(.bss);
        build/src/libultra/io/pfsnumfiles.o(.bss);
        build/src/libultra/io/pfsfilestate.o(.bss);
        build/src/libultra/libc/sprintf.o(.bss);
        build/src/libultra/os/invaldcache.o(.bss);
        build/src/libultra/io/pidma.o(.bss);
        build/src/libultra/os/invalicache.o(.bss);
        build/src/libultra/libc/bzero.o(.bss);
        build/src/libultra/io/aisetfreq.o(.bss);
        build/src/libultra/audio/bnkf.o(.bss);
        build/src/libultra/io/aigetlen.o(.bss);
        build/src/libultra/io/aisetnextbuf.o(.bss);
        build/src/libultra/os/probetlb.o(.bss);
        build/src/libultra/os/interrupt.o(.bss);
        build/src/libultra/os/thread.o(.bss);
        build/src/libultra/os/exceptasm.o(.bss);
        build/src/libultra/os/getcount.o(.bss);
        build/src/libultra/os/timerintr.o(.bss);
        build/src/libultra/io/vi.o(.bss);
        build/src/libultra/io/siacs.o(.bss);
        build/src/libultra/io/sirawdma.o(.bss);
        build/src/libultra/io/spsetstat.o(.bss);
        build/src/libultra/libc/bcopy.o(.bss);
        build/src/libultra/os/writebackdcache.o(.bss);
        build/src/libultra/io/spsetpc.o(.bss);
        build/src/libultra/io/sprawdma.o(.bss);
        build/src/libultra/io/sp.o(.bss);
        build/src/libultra/io/spgetstat.o(.bss);
        build/src/libultra/os/getthreadpri.o(.bss);
        build/src/libultra/io/vigetcurrcontext.o(.bss);
        build/src/libultra/io/viswapcontext.o(.bss);
        build/src/libultra/io/piacs.o(.bss);
        build/src/libultra/io/pirawdma.o(.bss);
        build/src/libultra/io/devmgr.o(.bss);
        build/src/libultra/os/setsr.o(.bss);
        build/src/libultra/os/getsr.o(.bss);
        build/src/libultra/os/setfpccsr.o(.bss);
        build/src/libultra/io/sirawread.o(.bss);
        build/src/libultra/io/sirawwrite.o(.bss);
        build/src/libultra/os/maptlbrdb.o(.bss);
        build/src/libultra/io/pirawread.o(.bss);
        build/src/libultra/libc/ll.o(.bss);
        build/src/libultra/os/settimer.o(.bss);
        build/src/libultra/gu/mtxutil.o(.bss);
        build/src/libultra/io/conteepread.o(.bss);
        build/src/libultra/io/conteepwrite.o(.bss);
        build/src/libultra/io/contpfs.o(.bss);
        build/src/libultra/io/pfschecker.o(.bss);
        build/src/libultra/io/contramread.o(.bss);
        build/src/libultra/io/contramwrite.o(.bss);
        build/src/libultra/libc/xprintf.o(.bss);
        build/src/libultra/libc/string.o(.bss);
        build/src/libultra/os/jammesg.o(.bss);
        build/src/libultra/io/pigetcmdq.o(.bss);
        build/src/libultra/io/ai.o(.bss);
        build/src/libultra/debug/kdebugserver.o(.bss);
        build/src/libultra/os/syncputchars.o(.bss);
        build/src/libultra/os/setintmask.o(.bss);
        build/src/libultra/os/destroythread.o(.bss);
        build/src/libultra/os/setcompare.o(.bss);
        build/src/libultra/io/si.o(.bss);
        build/src/libultra/io/crc.o(.bss);
        build/src/libultra/libc/xlitob.o(.bss);
        build/src/libultra/libc/xldtob.o(.bss);
        build/src/libultra/os/getcause.o(.bss);
        build/src/libultra/os/atomic.o(.bss);
        build/src/libultra/libc/ldiv.o(.bss);
        build/asm/data/rspboot_text.o(.bss);
        build/asm/data/gspFast3D_text.o(.bss);
        build/asm/data/aspMain_text.o(.bss);
        . = ALIGN(., 16);
        main_BSS_END = .;
        main_BSS_SIZE = ABSOLUTE(main_BSS_END - main_BSS_START);
    }
    __romPos += SIZEOF(.main);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    main_ROM_END = __romPos;
    main_VRAM_END = .;

    ovl_A95D0_ROM_START = __romPos;
    ovl_A95D0_VRAM = ADDR(.ovl_A95D0);
    .ovl_A95D0 0x801DAFA0 : AT(ovl_A95D0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_A95D0_TEXT_START = .;
        build/src/ovl_A95D0/A95D0.o(.text);
        build/src/ovl_A95D0/AF8C0.o(.text);
        build/src/ovl_A95D0/B1880.o(.text);
        build/src/ovl_A95D0/B2510.o(.text);
        build/src/ovl_A95D0/B2A70.o(.text);
        build/src/ovl_A95D0/B3290.o(.text);
        build/src/ovl_A95D0/B3AA0.o(.text);
        build/src/ovl_A95D0/B55E0.o(.text);
        build/src/ovl_A95D0/B66E0.o(.text);
        build/src/ovl_A95D0/B97B0.o(.text);
        build/src/ovl_A95D0/BCFF0.o(.text);
        . = ALIGN(., 16);
        ovl_A95D0_TEXT_END = .;
        ovl_A95D0_TEXT_SIZE = ABSOLUTE(ovl_A95D0_TEXT_END - ovl_A95D0_TEXT_START);
        ovl_A95D0_DATA_START = .;
        build/src/ovl_A95D0/CAE70.o(.data);
        build/src/ovl_A95D0/F1F60.o(.data);
        build/src/ovl_A95D0/A95D0.o(.data);
        build/src/ovl_A95D0/A95D0.o(.rodata);
        build/src/ovl_A95D0/AF8C0.o(.data);
        build/src/ovl_A95D0/AF8C0.o(.rodata);
        build/src/ovl_A95D0/B1880.o(.data);
        build/src/ovl_A95D0/B1880.o(.rodata);
        build/src/ovl_A95D0/B2510.o(.data);
        build/src/ovl_A95D0/B2510.o(.rodata);
        build/src/ovl_A95D0/B2A70.o(.data);
        build/src/ovl_A95D0/B2A70.o(.rodata);
        build/src/ovl_A95D0/B3290.o(.data);
        build/src/ovl_A95D0/B3290.o(.rodata);
        build/src/ovl_A95D0/B3AA0.o(.data);
        build/src/ovl_A95D0/B3AA0.o(.rodata);
        build/src/ovl_A95D0/B55E0.o(.data);
        build/src/ovl_A95D0/B55E0.o(.rodata);
        build/src/ovl_A95D0/B66E0.o(.data);
        build/src/ovl_A95D0/B66E0.o(.rodata);
        build/src/ovl_A95D0/B97B0.o(.data);
        build/src/ovl_A95D0/B97B0.o(.rodata);
        build/src/ovl_A95D0/BCFF0.o(.data);
        build/src/ovl_A95D0/BCFF0.o(.rodata);
        . = ALIGN(., 16);
        ovl_A95D0_DATA_END = .;
        ovl_A95D0_DATA_SIZE = ABSOLUTE(ovl_A95D0_DATA_END - ovl_A95D0_DATA_START);
    }
    ovl_A95D0_bss_VRAM = ADDR(.ovl_A95D0_bss);
    .ovl_A95D0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_A95D0_BSS_START = .;
        build/src/ovl_A95D0/CAE70.o(.bss);
        build/src/ovl_A95D0/A95D0.o(.bss);
        build/src/ovl_A95D0/AF8C0.o(.bss);
        build/src/ovl_A95D0/B1880.o(.bss);
        build/src/ovl_A95D0/B2510.o(.bss);
        build/src/ovl_A95D0/B2A70.o(.bss);
        build/src/ovl_A95D0/B3290.o(.bss);
        build/src/ovl_A95D0/B3AA0.o(.bss);
        build/src/ovl_A95D0/B55E0.o(.bss);
        build/src/ovl_A95D0/B66E0.o(.bss);
        build/src/ovl_A95D0/B97B0.o(.bss);
        build/src/ovl_A95D0/BCFF0.o(.bss);
        . = ALIGN(., 16);
        ovl_A95D0_BSS_END = .;
        ovl_A95D0_BSS_SIZE = ABSOLUTE(ovl_A95D0_BSS_END - ovl_A95D0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_A95D0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_A95D0_ROM_END = __romPos;
    ovl_A95D0_VRAM_END = .;

    assets_F6090_ROM_START = __romPos;
    assets_F6090_VRAM = ADDR(.assets_F6090);
    .assets_F6090 : AT(assets_F6090_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        assets_F6090_DATA_START = .;
        build/assets/assets_F6090.o(.data);
        assets_F6090_DATA_END = .;
        assets_F6090_DATA_SIZE = ABSOLUTE(assets_F6090_DATA_END - assets_F6090_DATA_START);
    }
    __romPos += SIZEOF(.assets_F6090);
    assets_F6090_ROM_END = __romPos;
    assets_F6090_VRAM_END = .;

    ovl_1B1FB0_ROM_START = __romPos;
    ovl_1B1FB0_VRAM = ADDR(.ovl_1B1FB0);
    .ovl_1B1FB0 0x802C5800 : AT(ovl_1B1FB0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B1FB0_TEXT_START = .;
        build/src/ovl_1B1FB0/1B1FB0.o(.text);
        . = ALIGN(., 16);
        ovl_1B1FB0_TEXT_END = .;
        ovl_1B1FB0_TEXT_SIZE = ABSOLUTE(ovl_1B1FB0_TEXT_END - ovl_1B1FB0_TEXT_START);
        ovl_1B1FB0_DATA_START = .;
        build/src/ovl_1B1FB0/1B1FB0.o(.data);
        . = ALIGN(., 16);
        ovl_1B1FB0_DATA_END = .;
        ovl_1B1FB0_DATA_SIZE = ABSOLUTE(ovl_1B1FB0_DATA_END - ovl_1B1FB0_DATA_START);
        ovl_1B1FB0_RODATA_START = .;
        build/src/ovl_1B1FB0/1B1FB0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1B1FB0_RODATA_END = .;
        ovl_1B1FB0_RODATA_SIZE = ABSOLUTE(ovl_1B1FB0_RODATA_END - ovl_1B1FB0_RODATA_START);
    }
    ovl_1B1FB0_bss_VRAM = ADDR(.ovl_1B1FB0_bss);
    .ovl_1B1FB0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B1FB0_BSS_START = .;
        build/src/ovl_1B1FB0/1B1FB0.o(.bss);
        . = ALIGN(., 16);
        ovl_1B1FB0_BSS_END = .;
        ovl_1B1FB0_BSS_SIZE = ABSOLUTE(ovl_1B1FB0_BSS_END - ovl_1B1FB0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1B1FB0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1B1FB0_ROM_END = __romPos;
    ovl_1B1FB0_VRAM_END = .;

    ovl_1B3EC0_ROM_START = __romPos;
    ovl_1B3EC0_VRAM = ADDR(.ovl_1B3EC0);
    .ovl_1B3EC0 0x802C5800 : AT(ovl_1B3EC0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B3EC0_TEXT_START = .;
        build/src/ovl_1B3EC0/1B3EC0.o(.text);
        . = ALIGN(., 16);
        ovl_1B3EC0_TEXT_END = .;
        ovl_1B3EC0_TEXT_SIZE = ABSOLUTE(ovl_1B3EC0_TEXT_END - ovl_1B3EC0_TEXT_START);
        ovl_1B3EC0_DATA_START = .;
        build/src/ovl_1B3EC0/1B3EC0.o(.data);
        . = ALIGN(., 16);
        ovl_1B3EC0_DATA_END = .;
        ovl_1B3EC0_DATA_SIZE = ABSOLUTE(ovl_1B3EC0_DATA_END - ovl_1B3EC0_DATA_START);
        ovl_1B3EC0_RODATA_START = .;
        build/src/ovl_1B3EC0/1B3EC0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1B3EC0_RODATA_END = .;
        ovl_1B3EC0_RODATA_SIZE = ABSOLUTE(ovl_1B3EC0_RODATA_END - ovl_1B3EC0_RODATA_START);
    }
    ovl_1B3EC0_bss_VRAM = ADDR(.ovl_1B3EC0_bss);
    .ovl_1B3EC0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B3EC0_BSS_START = .;
        build/src/ovl_1B3EC0/1B3EC0.o(.bss);
        . = ALIGN(., 16);
        ovl_1B3EC0_BSS_END = .;
        ovl_1B3EC0_BSS_SIZE = ABSOLUTE(ovl_1B3EC0_BSS_END - ovl_1B3EC0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1B3EC0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1B3EC0_ROM_END = __romPos;
    ovl_1B3EC0_VRAM_END = .;

    ovl_1B55A0_ROM_START = __romPos;
    ovl_1B55A0_VRAM = ADDR(.ovl_1B55A0);
    .ovl_1B55A0 0x802C5800 : AT(ovl_1B55A0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B55A0_TEXT_START = .;
        build/src/ovl_1B55A0/1B55A0.o(.text);
        . = ALIGN(., 16);
        ovl_1B55A0_TEXT_END = .;
        ovl_1B55A0_TEXT_SIZE = ABSOLUTE(ovl_1B55A0_TEXT_END - ovl_1B55A0_TEXT_START);
        ovl_1B55A0_DATA_START = .;
        build/src/ovl_1B55A0/1B55A0.o(.data);
        . = ALIGN(., 16);
        ovl_1B55A0_DATA_END = .;
        ovl_1B55A0_DATA_SIZE = ABSOLUTE(ovl_1B55A0_DATA_END - ovl_1B55A0_DATA_START);
        ovl_1B55A0_RODATA_START = .;
        build/src/ovl_1B55A0/1B55A0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1B55A0_RODATA_END = .;
        ovl_1B55A0_RODATA_SIZE = ABSOLUTE(ovl_1B55A0_RODATA_END - ovl_1B55A0_RODATA_START);
    }
    ovl_1B55A0_bss_VRAM = ADDR(.ovl_1B55A0_bss);
    .ovl_1B55A0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B55A0_BSS_START = .;
        build/src/ovl_1B55A0/1B55A0.o(.bss);
        . = ALIGN(., 16);
        ovl_1B55A0_BSS_END = .;
        ovl_1B55A0_BSS_SIZE = ABSOLUTE(ovl_1B55A0_BSS_END - ovl_1B55A0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1B55A0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1B55A0_ROM_END = __romPos;
    ovl_1B55A0_VRAM_END = .;

    ovl_1B9440_ROM_START = __romPos;
    ovl_1B9440_VRAM = ADDR(.ovl_1B9440);
    .ovl_1B9440 0x802C5800 : AT(ovl_1B9440_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B9440_TEXT_START = .;
        build/src/ovl_1B9440/1B9440.o(.text);
        . = ALIGN(., 16);
        ovl_1B9440_TEXT_END = .;
        ovl_1B9440_TEXT_SIZE = ABSOLUTE(ovl_1B9440_TEXT_END - ovl_1B9440_TEXT_START);
        ovl_1B9440_DATA_START = .;
        build/src/ovl_1B9440/1B9440.o(.data);
        . = ALIGN(., 16);
        ovl_1B9440_DATA_END = .;
        ovl_1B9440_DATA_SIZE = ABSOLUTE(ovl_1B9440_DATA_END - ovl_1B9440_DATA_START);
        ovl_1B9440_RODATA_START = .;
        build/src/ovl_1B9440/1B9440.o(.rodata);
        . = ALIGN(., 16);
        ovl_1B9440_RODATA_END = .;
        ovl_1B9440_RODATA_SIZE = ABSOLUTE(ovl_1B9440_RODATA_END - ovl_1B9440_RODATA_START);
    }
    ovl_1B9440_bss_VRAM = ADDR(.ovl_1B9440_bss);
    .ovl_1B9440_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1B9440_BSS_START = .;
        build/src/ovl_1B9440/1B9440.o(.bss);
        . = ALIGN(., 16);
        ovl_1B9440_BSS_END = .;
        ovl_1B9440_BSS_SIZE = ABSOLUTE(ovl_1B9440_BSS_END - ovl_1B9440_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1B9440);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1B9440_ROM_END = __romPos;
    ovl_1B9440_VRAM_END = .;

    ovl_1BC890_ROM_START = __romPos;
    ovl_1BC890_VRAM = ADDR(.ovl_1BC890);
    .ovl_1BC890 0x802C5800 : AT(ovl_1BC890_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1BC890_TEXT_START = .;
        build/src/ovl_1BC890/1BC890.o(.text);
        . = ALIGN(., 16);
        ovl_1BC890_TEXT_END = .;
        ovl_1BC890_TEXT_SIZE = ABSOLUTE(ovl_1BC890_TEXT_END - ovl_1BC890_TEXT_START);
        ovl_1BC890_DATA_START = .;
        build/src/ovl_1BC890/1BC890.o(.data);
        . = ALIGN(., 16);
        ovl_1BC890_DATA_END = .;
        ovl_1BC890_DATA_SIZE = ABSOLUTE(ovl_1BC890_DATA_END - ovl_1BC890_DATA_START);
        ovl_1BC890_RODATA_START = .;
        build/src/ovl_1BC890/1BC890.o(.rodata);
        . = ALIGN(., 16);
        ovl_1BC890_RODATA_END = .;
        ovl_1BC890_RODATA_SIZE = ABSOLUTE(ovl_1BC890_RODATA_END - ovl_1BC890_RODATA_START);
    }
    ovl_1BC890_bss_VRAM = ADDR(.ovl_1BC890_bss);
    .ovl_1BC890_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1BC890_BSS_START = .;
        build/src/ovl_1BC890/1BC890.o(.bss);
        . = ALIGN(., 16);
        ovl_1BC890_BSS_END = .;
        ovl_1BC890_BSS_SIZE = ABSOLUTE(ovl_1BC890_BSS_END - ovl_1BC890_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1BC890);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1BC890_ROM_END = __romPos;
    ovl_1BC890_VRAM_END = .;

    ovl_1BE0B0_ROM_START = __romPos;
    ovl_1BE0B0_VRAM = ADDR(.ovl_1BE0B0);
    .ovl_1BE0B0 0x802C5800 : AT(ovl_1BE0B0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1BE0B0_TEXT_START = .;
        build/src/ovl_1BE0B0/1BE0B0.o(.text);
        . = ALIGN(., 16);
        ovl_1BE0B0_TEXT_END = .;
        ovl_1BE0B0_TEXT_SIZE = ABSOLUTE(ovl_1BE0B0_TEXT_END - ovl_1BE0B0_TEXT_START);
        ovl_1BE0B0_DATA_START = .;
        build/src/ovl_1BE0B0/1BE0B0.o(.data);
        . = ALIGN(., 16);
        ovl_1BE0B0_DATA_END = .;
        ovl_1BE0B0_DATA_SIZE = ABSOLUTE(ovl_1BE0B0_DATA_END - ovl_1BE0B0_DATA_START);
        ovl_1BE0B0_RODATA_START = .;
        build/src/ovl_1BE0B0/1BE0B0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1BE0B0_RODATA_END = .;
        ovl_1BE0B0_RODATA_SIZE = ABSOLUTE(ovl_1BE0B0_RODATA_END - ovl_1BE0B0_RODATA_START);
    }
    ovl_1BE0B0_bss_VRAM = ADDR(.ovl_1BE0B0_bss);
    .ovl_1BE0B0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1BE0B0_BSS_START = .;
        build/src/ovl_1BE0B0/1BE0B0.o(.bss);
        . = ALIGN(., 16);
        ovl_1BE0B0_BSS_END = .;
        ovl_1BE0B0_BSS_SIZE = ABSOLUTE(ovl_1BE0B0_BSS_END - ovl_1BE0B0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1BE0B0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1BE0B0_ROM_END = __romPos;
    ovl_1BE0B0_VRAM_END = .;

    ovl_1BFF50_ROM_START = __romPos;
    ovl_1BFF50_VRAM = ADDR(.ovl_1BFF50);
    .ovl_1BFF50 0x802C5800 : AT(ovl_1BFF50_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1BFF50_TEXT_START = .;
        build/src/ovl_1BFF50/1BFF50.o(.text);
        build/src/ovl_1BFF50/1C17E0.o(.text);
        . = ALIGN(., 16);
        ovl_1BFF50_TEXT_END = .;
        ovl_1BFF50_TEXT_SIZE = ABSOLUTE(ovl_1BFF50_TEXT_END - ovl_1BFF50_TEXT_START);
        ovl_1BFF50_DATA_START = .;
        build/src/ovl_1BFF50/1BFF50.o(.data);
        build/src/ovl_1BFF50/1BFF50.o(.rodata);
        build/src/ovl_1BFF50/1C17E0.o(.data);
        build/src/ovl_1BFF50/1C17E0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1BFF50_DATA_END = .;
        ovl_1BFF50_DATA_SIZE = ABSOLUTE(ovl_1BFF50_DATA_END - ovl_1BFF50_DATA_START);
    }
    ovl_1BFF50_bss_VRAM = ADDR(.ovl_1BFF50_bss);
    .ovl_1BFF50_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1BFF50_BSS_START = .;
        build/src/ovl_1BFF50/1BFF50.o(.bss);
        build/src/ovl_1BFF50/1C17E0.o(.bss);
        . = ALIGN(., 16);
        ovl_1BFF50_BSS_END = .;
        ovl_1BFF50_BSS_SIZE = ABSOLUTE(ovl_1BFF50_BSS_END - ovl_1BFF50_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1BFF50);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1BFF50_ROM_END = __romPos;
    ovl_1BFF50_VRAM_END = .;

    ovl_1C2250_ROM_START = __romPos;
    ovl_1C2250_VRAM = ADDR(.ovl_1C2250);
    .ovl_1C2250 0x802C5800 : AT(ovl_1C2250_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C2250_TEXT_START = .;
        build/src/ovl_1C2250/1C2250.o(.text);
        . = ALIGN(., 16);
        ovl_1C2250_TEXT_END = .;
        ovl_1C2250_TEXT_SIZE = ABSOLUTE(ovl_1C2250_TEXT_END - ovl_1C2250_TEXT_START);
        ovl_1C2250_DATA_START = .;
        build/src/ovl_1C2250/1C2250.o(.data);
        . = ALIGN(., 16);
        ovl_1C2250_DATA_END = .;
        ovl_1C2250_DATA_SIZE = ABSOLUTE(ovl_1C2250_DATA_END - ovl_1C2250_DATA_START);
        ovl_1C2250_RODATA_START = .;
        build/src/ovl_1C2250/1C2250.o(.rodata);
        . = ALIGN(., 16);
        ovl_1C2250_RODATA_END = .;
        ovl_1C2250_RODATA_SIZE = ABSOLUTE(ovl_1C2250_RODATA_END - ovl_1C2250_RODATA_START);
    }
    ovl_1C2250_bss_VRAM = ADDR(.ovl_1C2250_bss);
    .ovl_1C2250_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C2250_BSS_START = .;
        build/src/ovl_1C2250/1C2250.o(.bss);
        . = ALIGN(., 16);
        ovl_1C2250_BSS_END = .;
        ovl_1C2250_BSS_SIZE = ABSOLUTE(ovl_1C2250_BSS_END - ovl_1C2250_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1C2250);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1C2250_ROM_END = __romPos;
    ovl_1C2250_VRAM_END = .;

    ovl_1C3780_ROM_START = __romPos;
    ovl_1C3780_VRAM = ADDR(.ovl_1C3780);
    .ovl_1C3780 0x802C5800 : AT(ovl_1C3780_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C3780_TEXT_START = .;
        build/src/ovl_1C3780/1C3780.o(.text);
        . = ALIGN(., 16);
        ovl_1C3780_TEXT_END = .;
        ovl_1C3780_TEXT_SIZE = ABSOLUTE(ovl_1C3780_TEXT_END - ovl_1C3780_TEXT_START);
        ovl_1C3780_DATA_START = .;
        build/src/ovl_1C3780/1C3780.o(.data);
        . = ALIGN(., 16);
        ovl_1C3780_DATA_END = .;
        ovl_1C3780_DATA_SIZE = ABSOLUTE(ovl_1C3780_DATA_END - ovl_1C3780_DATA_START);
        ovl_1C3780_RODATA_START = .;
        build/src/ovl_1C3780/1C3780.o(.rodata);
        . = ALIGN(., 16);
        ovl_1C3780_RODATA_END = .;
        ovl_1C3780_RODATA_SIZE = ABSOLUTE(ovl_1C3780_RODATA_END - ovl_1C3780_RODATA_START);
    }
    ovl_1C3780_bss_VRAM = ADDR(.ovl_1C3780_bss);
    .ovl_1C3780_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C3780_BSS_START = .;
        build/src/ovl_1C3780/1C3780.o(.bss);
        . = ALIGN(., 16);
        ovl_1C3780_BSS_END = .;
        ovl_1C3780_BSS_SIZE = ABSOLUTE(ovl_1C3780_BSS_END - ovl_1C3780_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1C3780);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1C3780_ROM_END = __romPos;
    ovl_1C3780_VRAM_END = .;

    ovl_1C3D00_ROM_START = __romPos;
    ovl_1C3D00_VRAM = ADDR(.ovl_1C3D00);
    .ovl_1C3D00 0x802C5800 : AT(ovl_1C3D00_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C3D00_TEXT_START = .;
        build/src/ovl_1C3D00/1C3D00.o(.text);
        . = ALIGN(., 16);
        ovl_1C3D00_TEXT_END = .;
        ovl_1C3D00_TEXT_SIZE = ABSOLUTE(ovl_1C3D00_TEXT_END - ovl_1C3D00_TEXT_START);
        ovl_1C3D00_DATA_START = .;
        build/src/ovl_1C3D00/1C3D00.o(.data);
        . = ALIGN(., 16);
        ovl_1C3D00_DATA_END = .;
        ovl_1C3D00_DATA_SIZE = ABSOLUTE(ovl_1C3D00_DATA_END - ovl_1C3D00_DATA_START);
        ovl_1C3D00_RODATA_START = .;
        build/src/ovl_1C3D00/1C3D00.o(.rodata);
        . = ALIGN(., 16);
        ovl_1C3D00_RODATA_END = .;
        ovl_1C3D00_RODATA_SIZE = ABSOLUTE(ovl_1C3D00_RODATA_END - ovl_1C3D00_RODATA_START);
    }
    ovl_1C3D00_bss_VRAM = ADDR(.ovl_1C3D00_bss);
    .ovl_1C3D00_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C3D00_BSS_START = .;
        build/src/ovl_1C3D00/1C3D00.o(.bss);
        . = ALIGN(., 16);
        ovl_1C3D00_BSS_END = .;
        ovl_1C3D00_BSS_SIZE = ABSOLUTE(ovl_1C3D00_BSS_END - ovl_1C3D00_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1C3D00);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1C3D00_ROM_END = __romPos;
    ovl_1C3D00_VRAM_END = .;

    ovl_1C43F0_ROM_START = __romPos;
    ovl_1C43F0_VRAM = ADDR(.ovl_1C43F0);
    .ovl_1C43F0 0x802C5800 : AT(ovl_1C43F0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C43F0_TEXT_START = .;
        build/src/ovl_1C43F0/1C43F0.o(.text);
        . = ALIGN(., 16);
        ovl_1C43F0_TEXT_END = .;
        ovl_1C43F0_TEXT_SIZE = ABSOLUTE(ovl_1C43F0_TEXT_END - ovl_1C43F0_TEXT_START);
        ovl_1C43F0_DATA_START = .;
        build/src/ovl_1C43F0/1C43F0.o(.data);
        . = ALIGN(., 16);
        ovl_1C43F0_DATA_END = .;
        ovl_1C43F0_DATA_SIZE = ABSOLUTE(ovl_1C43F0_DATA_END - ovl_1C43F0_DATA_START);
        ovl_1C43F0_RODATA_START = .;
        build/src/ovl_1C43F0/1C43F0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1C43F0_RODATA_END = .;
        ovl_1C43F0_RODATA_SIZE = ABSOLUTE(ovl_1C43F0_RODATA_END - ovl_1C43F0_RODATA_START);
    }
    ovl_1C43F0_bss_VRAM = ADDR(.ovl_1C43F0_bss);
    .ovl_1C43F0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C43F0_BSS_START = .;
        build/src/ovl_1C43F0/1C43F0.o(.bss);
        . = ALIGN(., 16);
        ovl_1C43F0_BSS_END = .;
        ovl_1C43F0_BSS_SIZE = ABSOLUTE(ovl_1C43F0_BSS_END - ovl_1C43F0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1C43F0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1C43F0_ROM_END = __romPos;
    ovl_1C43F0_VRAM_END = .;

    ovl_1C49A0_ROM_START = __romPos;
    ovl_1C49A0_VRAM = ADDR(.ovl_1C49A0);
    .ovl_1C49A0 0x802C5800 : AT(ovl_1C49A0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C49A0_TEXT_START = .;
        build/src/ovl_1C49A0/1C49A0.o(.text);
        . = ALIGN(., 16);
        ovl_1C49A0_TEXT_END = .;
        ovl_1C49A0_TEXT_SIZE = ABSOLUTE(ovl_1C49A0_TEXT_END - ovl_1C49A0_TEXT_START);
        ovl_1C49A0_DATA_START = .;
        build/src/ovl_1C49A0/1C49A0.o(.data);
        . = ALIGN(., 16);
        ovl_1C49A0_DATA_END = .;
        ovl_1C49A0_DATA_SIZE = ABSOLUTE(ovl_1C49A0_DATA_END - ovl_1C49A0_DATA_START);
        ovl_1C49A0_RODATA_START = .;
        build/src/ovl_1C49A0/1C49A0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1C49A0_RODATA_END = .;
        ovl_1C49A0_RODATA_SIZE = ABSOLUTE(ovl_1C49A0_RODATA_END - ovl_1C49A0_RODATA_START);
    }
    ovl_1C49A0_bss_VRAM = ADDR(.ovl_1C49A0_bss);
    .ovl_1C49A0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C49A0_BSS_START = .;
        build/src/ovl_1C49A0/1C49A0.o(.bss);
        . = ALIGN(., 16);
        ovl_1C49A0_BSS_END = .;
        ovl_1C49A0_BSS_SIZE = ABSOLUTE(ovl_1C49A0_BSS_END - ovl_1C49A0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1C49A0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1C49A0_ROM_END = __romPos;
    ovl_1C49A0_VRAM_END = .;

    ovl_1C66D0_ROM_START = __romPos;
    ovl_1C66D0_VRAM = ADDR(.ovl_1C66D0);
    .ovl_1C66D0 0x802C5800 : AT(ovl_1C66D0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C66D0_TEXT_START = .;
        build/src/ovl_1C66D0/1C66D0.o(.text);
        . = ALIGN(., 16);
        ovl_1C66D0_TEXT_END = .;
        ovl_1C66D0_TEXT_SIZE = ABSOLUTE(ovl_1C66D0_TEXT_END - ovl_1C66D0_TEXT_START);
        ovl_1C66D0_DATA_START = .;
        build/src/ovl_1C66D0/1C66D0.o(.data);
        . = ALIGN(., 16);
        ovl_1C66D0_DATA_END = .;
        ovl_1C66D0_DATA_SIZE = ABSOLUTE(ovl_1C66D0_DATA_END - ovl_1C66D0_DATA_START);
        ovl_1C66D0_RODATA_START = .;
        build/src/ovl_1C66D0/1C66D0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1C66D0_RODATA_END = .;
        ovl_1C66D0_RODATA_SIZE = ABSOLUTE(ovl_1C66D0_RODATA_END - ovl_1C66D0_RODATA_START);
    }
    ovl_1C66D0_bss_VRAM = ADDR(.ovl_1C66D0_bss);
    .ovl_1C66D0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C66D0_BSS_START = .;
        build/src/ovl_1C66D0/1C66D0.o(.bss);
        . = ALIGN(., 16);
        ovl_1C66D0_BSS_END = .;
        ovl_1C66D0_BSS_SIZE = ABSOLUTE(ovl_1C66D0_BSS_END - ovl_1C66D0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1C66D0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1C66D0_ROM_END = __romPos;
    ovl_1C66D0_VRAM_END = .;

    ovl_1C9150_ROM_START = __romPos;
    ovl_1C9150_VRAM = ADDR(.ovl_1C9150);
    .ovl_1C9150 0x802C5800 : AT(ovl_1C9150_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C9150_TEXT_START = .;
        build/src/ovl_1C9150/1C9150.o(.text);
        . = ALIGN(., 16);
        ovl_1C9150_TEXT_END = .;
        ovl_1C9150_TEXT_SIZE = ABSOLUTE(ovl_1C9150_TEXT_END - ovl_1C9150_TEXT_START);
        ovl_1C9150_DATA_START = .;
        build/src/ovl_1C9150/1C9150.o(.data);
        . = ALIGN(., 16);
        ovl_1C9150_DATA_END = .;
        ovl_1C9150_DATA_SIZE = ABSOLUTE(ovl_1C9150_DATA_END - ovl_1C9150_DATA_START);
        ovl_1C9150_RODATA_START = .;
        build/src/ovl_1C9150/1C9150.o(.rodata);
        . = ALIGN(., 16);
        ovl_1C9150_RODATA_END = .;
        ovl_1C9150_RODATA_SIZE = ABSOLUTE(ovl_1C9150_RODATA_END - ovl_1C9150_RODATA_START);
    }
    ovl_1C9150_bss_VRAM = ADDR(.ovl_1C9150_bss);
    .ovl_1C9150_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1C9150_BSS_START = .;
        build/src/ovl_1C9150/1C9150.o(.bss);
        . = ALIGN(., 16);
        ovl_1C9150_BSS_END = .;
        ovl_1C9150_BSS_SIZE = ABSOLUTE(ovl_1C9150_BSS_END - ovl_1C9150_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1C9150);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1C9150_ROM_END = __romPos;
    ovl_1C9150_VRAM_END = .;

    ovl_1CA480_ROM_START = __romPos;
    ovl_1CA480_VRAM = ADDR(.ovl_1CA480);
    .ovl_1CA480 0x802C5800 : AT(ovl_1CA480_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CA480_TEXT_START = .;
        build/src/ovl_1CA480/1CA480.o(.text);
        . = ALIGN(., 16);
        ovl_1CA480_TEXT_END = .;
        ovl_1CA480_TEXT_SIZE = ABSOLUTE(ovl_1CA480_TEXT_END - ovl_1CA480_TEXT_START);
        ovl_1CA480_DATA_START = .;
        build/src/ovl_1CA480/1CA480.o(.data);
        . = ALIGN(., 16);
        ovl_1CA480_DATA_END = .;
        ovl_1CA480_DATA_SIZE = ABSOLUTE(ovl_1CA480_DATA_END - ovl_1CA480_DATA_START);
        ovl_1CA480_RODATA_START = .;
        build/src/ovl_1CA480/1CA480.o(.rodata);
        . = ALIGN(., 16);
        ovl_1CA480_RODATA_END = .;
        ovl_1CA480_RODATA_SIZE = ABSOLUTE(ovl_1CA480_RODATA_END - ovl_1CA480_RODATA_START);
    }
    ovl_1CA480_bss_VRAM = ADDR(.ovl_1CA480_bss);
    .ovl_1CA480_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CA480_BSS_START = .;
        build/src/ovl_1CA480/1CA480.o(.bss);
        . = ALIGN(., 16);
        ovl_1CA480_BSS_END = .;
        ovl_1CA480_BSS_SIZE = ABSOLUTE(ovl_1CA480_BSS_END - ovl_1CA480_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1CA480);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1CA480_ROM_END = __romPos;
    ovl_1CA480_VRAM_END = .;

    ovl_1CAE40_ROM_START = __romPos;
    ovl_1CAE40_VRAM = ADDR(.ovl_1CAE40);
    .ovl_1CAE40 0x802C5800 : AT(ovl_1CAE40_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CAE40_TEXT_START = .;
        build/src/ovl_1CAE40/1CAE40.o(.text);
        . = ALIGN(., 16);
        ovl_1CAE40_TEXT_END = .;
        ovl_1CAE40_TEXT_SIZE = ABSOLUTE(ovl_1CAE40_TEXT_END - ovl_1CAE40_TEXT_START);
        ovl_1CAE40_DATA_START = .;
        build/src/ovl_1CAE40/1CAE40.o(.data);
        . = ALIGN(., 16);
        ovl_1CAE40_DATA_END = .;
        ovl_1CAE40_DATA_SIZE = ABSOLUTE(ovl_1CAE40_DATA_END - ovl_1CAE40_DATA_START);
        ovl_1CAE40_RODATA_START = .;
        build/src/ovl_1CAE40/1CAE40.o(.rodata);
        . = ALIGN(., 16);
        ovl_1CAE40_RODATA_END = .;
        ovl_1CAE40_RODATA_SIZE = ABSOLUTE(ovl_1CAE40_RODATA_END - ovl_1CAE40_RODATA_START);
    }
    ovl_1CAE40_bss_VRAM = ADDR(.ovl_1CAE40_bss);
    .ovl_1CAE40_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CAE40_BSS_START = .;
        build/src/ovl_1CAE40/1CAE40.o(.bss);
        . = ALIGN(., 16);
        ovl_1CAE40_BSS_END = .;
        ovl_1CAE40_BSS_SIZE = ABSOLUTE(ovl_1CAE40_BSS_END - ovl_1CAE40_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1CAE40);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1CAE40_ROM_END = __romPos;
    ovl_1CAE40_VRAM_END = .;

    ovl_1CBAF0_ROM_START = __romPos;
    ovl_1CBAF0_VRAM = ADDR(.ovl_1CBAF0);
    .ovl_1CBAF0 0x802C5800 : AT(ovl_1CBAF0_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CBAF0_TEXT_START = .;
        build/src/ovl_1CBAF0/1CBAF0.o(.text);
        . = ALIGN(., 16);
        ovl_1CBAF0_TEXT_END = .;
        ovl_1CBAF0_TEXT_SIZE = ABSOLUTE(ovl_1CBAF0_TEXT_END - ovl_1CBAF0_TEXT_START);
        ovl_1CBAF0_DATA_START = .;
        build/src/ovl_1CBAF0/1CBAF0.o(.data);
        . = ALIGN(., 16);
        ovl_1CBAF0_DATA_END = .;
        ovl_1CBAF0_DATA_SIZE = ABSOLUTE(ovl_1CBAF0_DATA_END - ovl_1CBAF0_DATA_START);
        ovl_1CBAF0_RODATA_START = .;
        build/src/ovl_1CBAF0/1CBAF0.o(.rodata);
        . = ALIGN(., 16);
        ovl_1CBAF0_RODATA_END = .;
        ovl_1CBAF0_RODATA_SIZE = ABSOLUTE(ovl_1CBAF0_RODATA_END - ovl_1CBAF0_RODATA_START);
    }
    ovl_1CBAF0_bss_VRAM = ADDR(.ovl_1CBAF0_bss);
    .ovl_1CBAF0_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CBAF0_BSS_START = .;
        build/src/ovl_1CBAF0/1CBAF0.o(.bss);
        . = ALIGN(., 16);
        ovl_1CBAF0_BSS_END = .;
        ovl_1CBAF0_BSS_SIZE = ABSOLUTE(ovl_1CBAF0_BSS_END - ovl_1CBAF0_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1CBAF0);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1CBAF0_ROM_END = __romPos;
    ovl_1CBAF0_VRAM_END = .;

    ovl_1CF180_ROM_START = __romPos;
    ovl_1CF180_VRAM = ADDR(.ovl_1CF180);
    .ovl_1CF180 0x802C5800 : AT(ovl_1CF180_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CF180_TEXT_START = .;
        build/src/ovl_1CF180/1CF180.o(.text);
        . = ALIGN(., 16);
        ovl_1CF180_TEXT_END = .;
        ovl_1CF180_TEXT_SIZE = ABSOLUTE(ovl_1CF180_TEXT_END - ovl_1CF180_TEXT_START);
        ovl_1CF180_DATA_START = .;
        build/src/ovl_1CF180/1CF180.o(.data);
        . = ALIGN(., 16);
        ovl_1CF180_DATA_END = .;
        ovl_1CF180_DATA_SIZE = ABSOLUTE(ovl_1CF180_DATA_END - ovl_1CF180_DATA_START);
        ovl_1CF180_RODATA_START = .;
        build/src/ovl_1CF180/1CF180.o(.rodata);
        . = ALIGN(., 16);
        ovl_1CF180_RODATA_END = .;
        ovl_1CF180_RODATA_SIZE = ABSOLUTE(ovl_1CF180_RODATA_END - ovl_1CF180_RODATA_START);
    }
    ovl_1CF180_bss_VRAM = ADDR(.ovl_1CF180_bss);
    .ovl_1CF180_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CF180_BSS_START = .;
        build/src/ovl_1CF180/1CF180.o(.bss);
        . = ALIGN(., 16);
        ovl_1CF180_BSS_END = .;
        ovl_1CF180_BSS_SIZE = ABSOLUTE(ovl_1CF180_BSS_END - ovl_1CF180_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1CF180);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1CF180_ROM_END = __romPos;
    ovl_1CF180_VRAM_END = .;

    ovl_1CFB60_ROM_START = __romPos;
    ovl_1CFB60_VRAM = ADDR(.ovl_1CFB60);
    .ovl_1CFB60 0x802C5800 : AT(ovl_1CFB60_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CFB60_TEXT_START = .;
        build/src/ovl_1CFB60/1CFB60.o(.text);
        . = ALIGN(., 16);
        ovl_1CFB60_TEXT_END = .;
        ovl_1CFB60_TEXT_SIZE = ABSOLUTE(ovl_1CFB60_TEXT_END - ovl_1CFB60_TEXT_START);
        ovl_1CFB60_DATA_START = .;
        build/src/ovl_1CFB60/1CFB60.o(.data);
        . = ALIGN(., 16);
        ovl_1CFB60_DATA_END = .;
        ovl_1CFB60_DATA_SIZE = ABSOLUTE(ovl_1CFB60_DATA_END - ovl_1CFB60_DATA_START);
        ovl_1CFB60_RODATA_START = .;
        build/src/ovl_1CFB60/1CFB60.o(.rodata);
        . = ALIGN(., 16);
        ovl_1CFB60_RODATA_END = .;
        ovl_1CFB60_RODATA_SIZE = ABSOLUTE(ovl_1CFB60_RODATA_END - ovl_1CFB60_RODATA_START);
    }
    ovl_1CFB60_bss_VRAM = ADDR(.ovl_1CFB60_bss);
    .ovl_1CFB60_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ovl_1CFB60_BSS_START = .;
        build/src/ovl_1CFB60/1CFB60.o(.bss);
        . = ALIGN(., 16);
        ovl_1CFB60_BSS_END = .;
        ovl_1CFB60_BSS_SIZE = ABSOLUTE(ovl_1CFB60_BSS_END - ovl_1CFB60_BSS_START);
    }
    __romPos += SIZEOF(.ovl_1CFB60);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    ovl_1CFB60_ROM_END = __romPos;
    ovl_1CFB60_VRAM_END = .;

    assets_1D11D0_ROM_START = __romPos;
    assets_1D11D0_VRAM = ADDR(.assets_1D11D0);
    .assets_1D11D0 : AT(assets_1D11D0_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        assets_1D11D0_DATA_START = .;
        build/assets/assets_1D11D0.o(.data);
        assets_1D11D0_DATA_END = .;
        assets_1D11D0_DATA_SIZE = ABSOLUTE(assets_1D11D0_DATA_END - assets_1D11D0_DATA_START);
    }
    __romPos += SIZEOF(.assets_1D11D0);
    assets_1D11D0_ROM_END = __romPos;
    assets_1D11D0_VRAM_END = .;

    /DISCARD/ :
    {
        *(*);
    }
}
