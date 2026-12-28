/* The parts of the memory outside the images. src/buffers defines them; none of it is in the ROM. The linker takes
   this script before waverace.ld, which discards every section it does not name. */
SECTIONS
{
    .audio_heap 0x80001000 (NOLOAD) : SUBALIGN(8) { build/src/buffers/audio_heap.o(.bss); }
    .audio_state 0x80038100 (NOLOAD) : SUBALIGN(8) { build/src/buffers/audio_state.o(.bss); }
    .task_buffers 0x80045800 (NOLOAD) : SUBALIGN(8) { build/src/buffers/task_buffers.o(.bss); }
    .depth_buffer 0x802A0000 (NOLOAD) : SUBALIGN(8) { build/src/buffers/depth_buffer.o(.bss); }
    .frame_buffers 0x8038F800 (NOLOAD) : SUBALIGN(8)
    {
        build/src/buffers/frame_buffers.o(.bss);
        gMemoryEnd = .;
    }
    . = 0;
}
