#include "s2/hlib.hpp"
#include "s2/event_overlay.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" unsigned s2_host_event_table_bytes() {
    return sizeof(shenmue::s2::g_eventFunctionTable);
}

extern "C" unsigned s2_host_read_table_header(const void *table) {
    static const unsigned char header[] = {0xe6, 0x2f, 0xf3, 0x6e, 0x01, 0xd0, 0xe3, 0x6f, 0x0b, 0x00, 0xf6, 0x6e};
    const unsigned bytes = shenmue::s2::HLib::GetTaskDataSize(table);
    if (bytes < 16 || memcmp(table, header, sizeof(header)) != 0) {
        fprintf(stderr, "Unsupported native table header at %p (%u bytes)\n", table, bytes);
        abort();
    }
    unsigned offset;
    memcpy(&offset, static_cast<const unsigned char *>(table) + 12, sizeof(offset));
    if (offset < 16 || offset >= bytes || (offset & 3)) {
        fprintf(stderr, "Invalid native table offset %u/%u\n", offset, bytes);
        abort();
    }
    return offset;
}
