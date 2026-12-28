/* One asset file at the segment address it was built for. ASSET_BASE is given on the command line. */
SECTIONS {
    .data ASSET_BASE : { *(.data) }
    /DISCARD/ : { *(*) }
}
