#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_WARN_HPP)
#define SHENMUE_S1_TASK_WARN_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stdbool.h>
#include <stdint.h>

#if defined(SHENMUE_WARN_OWNER) && defined(SHENMUE_S1_SHC) && \
    (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))

static const char *kWarningPhrases[51] = {
    "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9",
    "\xa1\xda\xa5\xdd\xa1\xbc\xa5\xc8\xa3\xc1\xa1\xa6\xb3\xc8\xc4\xa5\xa5\xbd\xa5\xb1\xa5\xc3\xa5\xc8\xa3\xb1\xa1\xdb",
    "\xa5\xd6\xa5\xed\xa5\xc3\xa5\xaf",
    "\xa5\xd5\xa5\xa1\xa5\xa4\xa5\xeb",
    "\xa5\xbb\xa1\xbc\xa5\xd6",
    "\xa5\xed\xa1\xbc\xa5\xc9",
    "\xa4\xaf\xa4\xc0\xa4\xb5\xa4\xa4\xa1\xa3",
    "\xa1\xa1\xa1\xa1\xa1\xa1""3\xa4\xcf\xa1\xa1\xa4\xa4""4\xa1\xa1\xa1\xa1\xa1\xa1""5\xa4\xa4\xa4\xa4\xa4\xa8""6"
        "\xa1\xa1\xa1\xa1\xa1\xa1""00",
    "\xa1\xd6\xbd\xe9\xb4\xfc\xb2\xbd\xa1\xd7",
    "\xa1\xd6\xa4\xb7\xa4\xe7\xa4\xad\xa4\xab\xa1\xd7",
    "b\xba\xc7\xc4\xe3\xa1\xd6\xa3\xb8\xa3\xb0""C\xa1\xd7\xa4\xce\xb6\xf5\xa4\xad\xa4\xac\xc9\xac\xcd\xd7h20",
    "b\xa4\xb5\xa4\xa4\xa4\xc6\xa4\xa4\xa1\xd6\xa3\xb8\xa3\xb0""C\xa1\xd7\xa4\xce\xa4\xa2\xa4\xad\xa4\xac\xa4\xd2"
        "\xa4\xc4\xa4\xe8\xa4\xa6h20",
    "\xa4\xe8\xa4\xed\xa4\xb7\xa4\xa4\xa4\xc7\xa4\xb9\xa4\xab\xa1\xa9""20",
    "00A\xa4\xf2\xc8\xb4\xa4\xad\xc1\xde\xa4\xb7\xa4\xb7\xa4\xbf\xa4\xea\xa1\xa2""0\xc5\xc5\xb8\xbb\xa4\xf2\xc0\xda""f"
        "\xb2\xf5\xa4\xec\xa4\xeb\xb2\xc4\xc7\xbd\xc0\xadg",
    "00A\xa4\xf2\xa1\xa2\xa4\xcc\xa4\xad\xa4\xb5\xa4\xb7\xa4\xb7\xa4\xbf\xa4\xea\xa1\xa2""0\xa4\xc7\xa4\xf3\xa4\xb2"
        "\xa4\xf3\xa4\xf2\xa1\xa2\xa4\xad""f\xa4\xb3\xa4\xef\xa4\xec\xa4\xeb\xa4\xab\xa4\xce\xa4\xa6\xa4\xbb\xa4\xa4g",
    "\xa4\xac\xc0\xb5\xbe\xef\xa4\xcb\xb9\xd4i\xbb\xcf\xa4\xe1\xa4\xab\xa4\xe9\xa4\xe4\xa4\xea\xc4\xbeq",
    "\xa4\xac\xa4\xbb\xa4\xa4\xa4\xb8\xa4\xe7\xa4\xa6\xa4\xcb""0\xa4\xaa\xa4\xb3\xa4\xcai0\xa4\xcf\xa4\xb8\xa4\xe1"
        "\xa4\xab\xa4\xe9\xa4\xe4\xa4\xea\xa4\xca\xa4\xaaq",
    "\xa4\xac\xbd\xaa\xce\xbb""a",
    "\xa4\xac\xa4\xb7\xa4\xe5\xa4\xa6\xa4\xea\xa4\xe7\xa4\xa6""a",
    "0D\xa5\xe1\xa5\xcb\xa5\xe5\xa1\xbc\xa4\xc7""0",
    "01A\xa4\xac\xc8\xb4\xa4\xb1""e",
    "01A\xa4\xac\xa4\xcc\xa4\xb1""e",
    "00A\xa4\xf2""0B\xa4\xcb""0\xc1\xde\xa4\xb7\xa4\xc6G",
    "00A\xa4\xf2""0u\xa4\xcb""0\xa4\xb5\xa4\xb7\xa4\xc6G",
    "0001A\xa4\xf2""0\xa5\xc1\xa5\xa7\xa5\xc3\xa5\xaf\xa4\xb7""e00A\xa4\xce",
    "H01ED\xa4\xac\xa4\xdf\xa4\xc4\xa4\xab\xa4\xeak\xa1\xa3""0",
    "\xa4\xb7\xa4\xde\xa4\xb7\xa4\xbf\xa1\xa3""20",
    "0E\xa4\xb9\xa4\xeb\xa4\xcb\xa4\xcf\xa1\xa2""0",
    "\xa4\xce\xa5\xaa\xa1\xbc\xa5\xd7\xa5\xf3\xa5\xdc\xa5\xbf\xa5\xf3\xa4\xf2",
    "\xa4\xb7\xa4\xc6\xa1\xa2""0\xa1\xce\xa3\xc4\xa3\xc9\xa3\xd3\xa3\xc3""7\xa1\xcf\xa4\xcb",
    "\xa4\xc6\xa4\xa4\xa4\xde\xa4\xb9\xa1\xa3",
    "\xa4\xc3\xa4\xbf\xa4\xea\xa4\xb7\xa4\xca\xa4\xa4\xa4\xc7G0D\xa4\xac",
    "\xa4\xac\xa4\xa2\xa4\xea\xa4\xde\xa4\xb9\xa1\xa3""20",
    "\xa4\xc7\xa4\xb9\xa1\xa3",
    "\xa4\xef\xa4\xeck\xa4\xc7\xa4\xb7\xa4\xbf\xa1\xa3""0",
    "\xa4\xac""0\xa4\xc7\xa4\xadk\xa4\xac\xa1\xa2M",
    "\xa4\xde\xa4\xbb\xa4\xf3",
    "TI\xa4\xf2\xb9\xd4\xa4\xc3\xa4\xc6G",
    "TJ\xa4\xf2\xa4\xaa\xa4\xb3\xa4\xca\xa4\xc3\xa4\xc6G",
    "\xa4\xef\xa4\xca\xa4\xa4\xa4\xc7G20",
    "\xa4\xb5\xa4\xec\xa4\xc6\xa4\xa4\xa4\xeb""A\xa4\xf2""0B\xa4\xcb""0",
    "\xa4\xe1\xa4\xde\xa4\xb9\xa4\xab\xa1\xa9""0\xa4\xbd\xa4\xce",
    "\xa4\xb7\xa4\xc6G20",
    "\xa1\xda""E\xa1\xa6""F\xa1\xdb\xa4\xb9\xa4\xeb",
    "00\xa4\xb3\xa4\xce\xa4\xde\xa4\xde""E\xa4\xf2",
    "\xa4\xad\xa4\xab\xa4\xef\xa4\xc3\xa4\xc6\xa4\xb7\xa4\xde\xa4\xa4\xa4\xde\xa4\xb9\xa4\xac\xa1\xa2""0\xa4\xbd"
        "\xa4\xec\xa4\xc7\xa4\xe2M",
    "\xa1\xda\xa5\xdd\xa1\xbc\xa5\xc8\xa3\xc1\xa1\xa6\xa4\xab\xa4\xaf\xa4\xc1\xa4\xe7\xa4\xa6\xa5\xbd\xa5\xb1\xa5\xc3"
        "\xa5\xc8\xa3\xb1\xa1\xdb",
    "\xa4\xb5\xa4\xec\xa4\xc6\xa4\xa4\xa4\xeb""A\xa4\xf2""0u\xa4\xcb""0",
    "\xa4\xb7\xa4\xbf""D\xa4\xcf\xa1\xa2""0\xa1\xce\xa3\xc4\xa3\xc9\xa3\xd3\xa3\xc3""7\xa1\xcf\xa4\xce\xa5\xc7"
        "\xa1\xbc\xa5\xbf\xa4\xc7\xa4\xb9\xa1\xa3""00",
    "\xa1\xce\xa3\xce\xa3\xe5\xa3\xf7\xa1\xa1\xa3\xc7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xcf\xa4\xcf\xa1\xa2""0\xa1\xce"
        "\xa3\xc4\xa3\xc9\xa3\xd3\xa3\xc3\xa3\xb1\xa1\xcf\xa4\xab\xa4\xe9",
    "\xa5\xd5\xa5\xea\xa1\xbc\xa5\xd0\xa5\xc8\xa5\xeb\xa1\xcf\xa4\xcf\xa1\xa2""0\xa1\xce\xa3\xc4\xa3\xc9\xa3\xd3"
        "\xa3\xc3\xa3\xb3\xa1\xcf",
};

static const char *kWarningLongPhrases[5] = {
    "00H001\xa1\xce\xa5\xaf\xa5\xea\xa5\xa2""D\xa1\xcf\xa4\xf2""E\xa4\xb7\xa4\xca\xa4\xa4\xa4\xc7""0\xa5\xbf\xa5\xa4"
        "\xa5\xc8\xa5\xeb",
    "001\xa1\xce\xa5\xaf\xa5\xea\xa5\xa2""D\xa1\xcf\xa4\xab\xa4\xe9""0\xa5\xb2\xa1\xbc\xa5\xe0\xa4\xf2",
    "\xa4\xb9\xa4\xeb\xa4\xab\xa1\xa2""0\xa5\xb9\xa5\xbf\xa1\xbc\xa5\xc8\xa5\xe1\xa5\xcb\xa5\xe5\xa1\xbc\xa4\xce""0"
        "\xa1\xce\xa3\xce\xa3\xe5\xa3\xf7\xa1\xa1\xa3\xc7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xcf\xa4\xf2",
    "\xa4\xac\xc0\xb5\xbe\xef\xa4\xcb\xb9\xd4i0\xba\xc6\xbb\xee\xb9\xd4\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3""20",
    "\xa4\xac\xa4\xbb\xa4\xa4\xa4\xb8\xa4\xe7\xa4\xa6\xa4\xcb""0\xa4\xaa\xa4\xb3\xa4\xcai0\xa4\xe2\xa4\xa6\xa4\xa4"
        "\xa4\xc1\xa4\xc9\xa1\xa2",
};

static const char kWarningDiscDigits[] = "\xa3\xb0\xa3\xb1\xa3\xb2\xa3\xb3";

static const char *kWarningKanji[28] = {
    "Y\xc8\xb4\xa4\xad\xc1\xde\xa4\xb7\xa4\xf2""0\xb9\xd4n",
    "01A\xa4\xac\xc1\xde\xa4\xb5\xa4\xc3\xa4\xc6\xa4\xa4k\xa1\xa3W0K",
    "0001\xc9\xac\xcd\xd7""C\xbf\xf4\xa4\xac\xc9\xd4\xc2\xad\xa4\xb7""e0K",
    "00\xa1\xa1H01A\xa4\xf2\xbb\xc8\xcd\xd1\xa4\xbb\xa4\xba\xa4\xcb""0\xa5\xb2\xa1\xbc\xa5\xe0\xa4\xf2\xbb\xcfp"
        "\xbe\xec\xb9\xe7r\xbb\xf6j",
    "UW0K",
    "0001E\xc3\xe6hN",
    "000001ER",
    "000001E\xa4\xac\xc0\xb5\xbe\xef\xa4\xcb\xb9\xd4\xa4\xef\xa4\xeck\xa4\xc7\xa4\xb7\xa4\xbf\xa1\xa3""20",
    "00UW20",
    "0001F\xc3\xe6hN",
    "000001FR",
    "00001FP",
    "000Z\xbf\xb7\xb5\xac\xba\xee\xc0\xae\xa4\xb7\xa4\xc6\xa4\xe2M",
    "0001A\xa4\xac""0I\xa4\xb5\xa4\xec\xa4\xc6\xa4\xa4k\xa1\xa3""0l20",
    "000001D\xa4\xf2\xba\xee\xc0\xae""a",
    "1A\xa4\xacI\xa4\xb5\xa4\xec\xa4\xc6\xa4\xa4k\xa1\xa3ls\xb9\xd4\xa4\xa6\xa4\xcb\xa4\xcf\xa1\xa2""0Io\xc1\xde"
        "\xa4\xb7\xa4\xc6GK",
    "0001\xc1\xaa\xc2\xf2w\xcb\xdc\xc2\xce""c\xb2\xa1""d\xc6\xfe\xa4\xec\xc2\xd8\xa4\xa8\xa4\xc6G20",
    "0001D\xa4\xf2\xba\xee\xc0\xae\xa4\xb7""eN",
    "00\xa1\xa1\xa1\xa1\xa1\xa1H1\xb0\xca\xc1\xb0\xa4\xce""A\xa4\xc8\xb0\xe3\xa4\xa4\xa4\xde\xa4\xb9\xa1\xa3""0"
        "\xb0\xca\xc1\xb0\xa4\xce""A\xa4\xcb\xc1\xde\xa4\xb7\xa4\xab\xa4\xa8\xa4\xc6Gs\xb9\xd4\xa4\xca\xa4\xc3\xa4\xbf"
        "\xbe\xec\xb9\xe7\xa1\xa2""0\xc1\xb4\xa4\xc6\xa4\xce\xc6\xe2\xcd\xc6\xa4\xac\xbd\xf1t",
    "000H",
    "0001x\xbb\xcf\xa4\xde\xa4\xea\xa4\xde\xa4\xb9\xa1\xa3""00\xcb\xdc\xc2\xce""c\xb2\xa1\xa4\xb7\xa4\xc6\xa1\xa2""0"
        "\xa1\xce\xa3\xc4\xa3\xc9\xa3\xd3\xa3\xc3\xa3\xb1\xa1\xcf\xa4\xcb\xc6\xfe\xa4\xec\xc2\xd8\xa4\xa8\xa4\xc6G20",
    "0001\xa1\xce\xa3\xb7\xa3\xb0\xbf\xcdy\xc0\xec\xcd\xd1\xa4\xce\xa5\xe2\xa1\xbc\xa5\xc9\xa4\xc7\xa4\xb9\xa1\xa3""00"
        "\xcb\xdc\xc2\xce""c\xb2\xa1\xa4\xb7\xa4\xc6\xa1\xa2""0\xa1\xce\xa3\xc4\xa3\xc9\xa3\xd3\xa3\xc3\xa3\xb3\xa1\xcf"
        "\xa4\xcb\xc6\xfe\xa4\xec\xc2\xd8\xa4\xa8\xa4\xc6G20",
    "9A\xb2\xe8\xcc\xcc\xa4\xd8\xcc\xe1\xa4\xea\xa4\xde\xa4\xb9\xa4\xab\xa1\xa9""20",
    "9B\xbb\xcf\xa4\xe1\xa4\xeb\xbb\xf6\xa4\xcf\xa4\xc7\xa4\xadk\xa1\xa3""00\xc2\xbe\xa4\xce""ED\xa4\xf2\xc1\xaa"
        "\xc2\xf2""9C\xc1\xaa\xa4\xf3\xa4\xc7G20",
    "0001\xba\xc6\xb3\xab\xbd\xe0\xc8\xf7\xc3\xe6hN",
    "00001\xba\xc6\xb3\xab""9D",
    "00001E9D",
    "00001\xbf\xb7\xb5\xac\xba\xee\xc0\xae""9D",
};

static const char *kWarningKana[28] = {
    "Y\xa4\xcc\xa4\xad\xa4\xb5\xa4\xb7\xa4\xf2""0\xa4\xaa\xa4\xb3\xa4\xcan",
    "01A\xa4\xac\xa4\xb5\xa4\xb5\xa4\xc3\xa4\xc6\xa4\xa4k\xa1\xa3X0L",
    "0001\xa4\xd2\xa4\xc4\xa4\xe8\xa4\xa6""C\xa4\xb9\xa4\xa6\xa4\xac\xa4\xd5\xa4\xbd\xa4\xaf\xa4\xb7""e0L",
    "00\xa1\xa1\xa1\xa1H01A\xa4\xf2\xa4\xb7\xa4\xe8\xa4\xa6\xa4\xbb\xa4\xba\xa4\xcb""0\xa5\xb2\xa1\xbc\xa5\xe0"
        "\xa4\xf2\xa4\xcf\xa4\xb8p\xa4\xd0\xa4\xa2\xa4\xa4r\xa4\xb3\xa4\xc8j",
    "VX0L",
    "0001E\xa4\xc1\xa4\xe5\xa4\xa6hO",
    "000001ES",
    "00001E\xa4\xac\xa4\xbb\xa4\xa4\xa4\xb8\xa4\xe7\xa4\xa6\xa4\xcb""0\xa4\xaa\xa4\xb3\xa4\xca\xa4\xef\xa4\xeck"
        "\xa4\xc7\xa4\xb7\xa4\xbf\xa1\xa3""20",
    "00VX20",
    "0001F\xa4\xc1\xa4\xe5\xa4\xa6hO",
    "000001FS",
    "0001FQ",
    "000\xa1\xa1Z\xa4\xb7\xa4\xf3\xa4\xad\xa4\xb5\xa4\xaf\xa4\xbb\xa4\xa4\xa4\xb7\xa4\xc6\xa4\xe2M",
    "0001A\xa4\xac""0J\xa4\xb5\xa4\xec\xa4\xc6\xa4\xa4k\xa1\xa3""0m20",
    "000001D\xa4\xf2\xa4\xb5\xa4\xaf\xa4\xbb\xa4\xa4""a",
    "1A\xa4\xacJ\xa4\xb5\xa4\xec\xa4\xc6\xa4\xa4k\xa1\xa3ms\xa4\xaa\xa4\xb3\xa4\xca\xa4\xa6\xa4\xcb\xa4\xcf\xa1\xa2"
        "0Jv\xa4\xb5\xa4\xb7\xa4\xc6GL",
    "0001\xa4\xbb\xa4\xf3\xa4\xbf\xa4\xafw\xa4\xdb\xa4\xf3\xa4\xbf\xa4\xa4""c\xa4\xaa""d\xa4\xa4\xa4\xec\xa4\xab"
        "\xa4\xa8\xa4\xc6G20",
    "0001D\xa4\xf2\xa4\xb5\xa4\xaf\xa4\xbb\xa4\xa4\xa4\xb7""eO",
    "00\xa1\xa1\xa1\xa1\xa1\xa1\xa1\xa1H1\xa4\xde\xa4\xa8\xa4\xce""A\xa4\xc8\xa4\xc1\xa4\xac\xa4\xa4\xa4\xde\xa4\xb9"
        "\xa1\xa3""0\xa4\xde\xa4\xa8\xa4\xce""A\xa4\xcb\xa1\xa2\xa4\xb5\xa4\xb7\xa4\xab\xa4\xa8\xa4\xc6Gs\xa4\xaa\xa4\xb3"
        "\xa4\xca\xa4\xc3\xa4\xbf\xa4\xd0\xa4\xa2\xa4\xa4\xa1\xa2""0\xa4\xb9\xa4\xd9\xa4\xc6\xa4\xce\xa4\xca\xa4\xa4"
        "\xa4\xe8\xa4\xa6\xa4\xac\xa1\xa2\xa4\xabt",
    "000H",
    "0001x\xa4\xcf\xa4\xb8\xa4\xde\xa4\xea\xa4\xde\xa4\xb9\xa1\xa3""00\xa4\xdb\xa4\xf3\xa4\xbf\xa4\xa4""c\xa4\xaa"
        "\xa4\xb7\xa4\xc6\xa1\xa2""0\xa1\xce\xa3\xc4\xa3\xc9\xa3\xd3\xa3\xc3\xa3\xb1\xa1\xcf\xa4\xcb\xa4\xa4\xa4\xec"
        "\xa4\xab\xa4\xa8\xa4\xc6G20",
    "0001\xa1\xce\xa3\xb7\xa3\xb0\xa4\xcb\xa4\xf3y\xa4\xbb\xa4\xf3\xa4\xe8\xa4\xa6\xa4\xce\xa5\xe2\xa1\xbc\xa5\xc9"
        "\xa4\xc7\xa4\xb9\xa1\xa3""00\xa4\xdb\xa4\xf3\xa4\xbf\xa4\xa4""c\xa4\xaa\xa4\xb7\xa4\xc6\xa1\xa2""0\xa1\xce"
        "\xa3\xc4\xa3\xc9\xa3\xd3\xa3\xc3\xa3\xb3\xa1\xcf\xa4\xcb\xa4\xa4\xa4\xec\xa4\xab\xa4\xa8\xa4\xc6G20",
    "9A\xa4\xac\xa4\xe1\xa4\xf3\xa4\xd8\xa1\xa2\xa4\xe2\xa4\xc9\xa4\xea\xa4\xde\xa4\xb9\xa4\xab\xa1\xa9""20",
    "9B\xa4\xcf\xa4\xb8\xa4\xe1\xa4\xeb\xa4\xb3\xa4\xc8\xa4\xcf\xa4\xc7\xa4\xadk\xa1\xa3""00\xa4\xdb\xa4\xab\xa4\xce"
        "ED\xa4\xf2\xa4\xbb\xa4\xf3\xa4\xbf\xa4\xaf""9C\xa4\xa8\xa4\xe9\xa4\xf3\xa4\xc7G20",
    "0001\xa4\xb5\xa4\xa4\xa4\xab\xa4\xa4\xa4\xb8\xa4\xe5\xa4\xf3\xa4\xd3\xa4\xc1\xa4\xe5\xa4\xa6hO",
    "0001\xa1\xd6\xa4\xb5\xa4\xa4\xa4\xab\xa4\xa4\xa1\xd7""9E\xa1\xd6\xa4\xb5\xa4\xa4\xa4\xab\xa4\xa4\xa1\xd7\xa4\xb7"
        "\xa4\xde\xa4\xb9\xa1\xa3""20",
    "0001E9EE\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3""20",
    "0001\xa1\xd6\xa4\xb7\xa4\xf3\xa4\xad\xa4\xb5\xa4\xaf\xa4\xbb\xa4\xa4\xa1\xd7""9E\xa1\xd6\xa4\xb7\xa4\xf3\xa4\xad"
        "\xa4\xb5\xa4\xaf\xa4\xbb\xa4\xa4\xa1\xd7\xa4\xb7\xa4\xde\xa4\xb9\xa1\xa3""20",
};

#elif defined(SHENMUE_WARN_OWNER) && defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)

static const char *kWarningEnglish[31] = {
    "%%%%@1Now checking the memory card.%Do not remove the memory card.@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A.%%A minimum of 80 "
        "free memory blocks%is required to save game data.@2%",
    "%%@1There is not enough%free memory blocks available.%%A minimum of 80 free memory blocks%is required to save "
        "game data.@2%",
    "%              @3YES@4      @5N O@6%%%@1Start a game without a memory card?%%Note that saving or loading of game"
        " data%is not possible without a memory card.%Continue?@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A.%%A minimum of 80 "
        "free memory blocks%is required to save game data.@2%",
    "%%@1Now Saving.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the "
        "memory card.@2%",
    "%%%%%@1Game save is complete.@2%",
    "%%%%%@1Attempt to save game unsuccessful.@2%",
    "%%%@1No memory card is inserted.%%Insert a memory card into%Expansion Socket 1 of Control Port A.@2%",
    "%%@1Now loading.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the "
        "memory card.@2%",
    "%%%%%@1Game load is complete.@2%",
    "%%%%@1Attempt to load game unsuccessful.%Retry loading of the game file.@2%",
    "%%        @3YES@4      @5N O@6%%%@1Unable to locate saved file.%Start a new game?@2%",
    "%%%%@1This memory card has not been formatted.%Format the memory card from the File Menu.@2%",
    "%%%%%@1The file has been created.@2%",
    "@1This memory card has not been formatted.%Format the memory card from the File Menu.%%To save now,%insert a "
        "formatted memory card into%Expansion Socket 1 of Control Port A.%%A minimum of 80 free memory blocks%is required"
        " to save game data.@2%",
    "%%%@1The selected file is data from DISC ^.%%Press the Open Button on the Dreamcast and%replace the current disc"
        " with DISC ^.@2%",
    "%%@1Creating file.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove "
        "the memory card.@2%",
    "%           @3YES@4      @5N O@6%%@1This memory card is different from%the one previously used. Insert the%"
        "previously used memory card.%Saving the game at this time will%cause the contents of this memory%card to be "
        "overwritten.%Continue?@2%",
    "%%%@3YES@4      @5N O@6%%",
    "%%@1A new game can only%be started from DISC 1.%%Press the Open Button%on the Dreamcast and%replace the current "
        "disc with DISC 1.@2%",
    "%%@1The [70 Person Free Battle] is a mode%specific to DISC 3.%%Press the Open Button on the Dreamcast and%"
        "replace the current disc with DISC 3.@2%",
    "%%         @3YES@4      @5N O@6%%%@1Return to title screen without%saving the [Cleared Game File]?@2%",
    "%%@1A game cannot be started%from [Cleared Game File].%%Select another game file%or select [New Game]%from the "
        "Start Menu.@2%",
    "%%@1Loading the [Resume File].%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt "
        "to remove the memory card.@2%",
    "%%%@1Attempt to load%the [Resume File] unsuccessful.%%Retrying.@2%",
    "%%%%@1Attempt to save unsuccessful.%%Retrying.@2%",
    "%%%%@1Attempt to create new file unsuccessful.%%Retrying.@2%",
    "%@1This playdata is for 60Hz display%only which is not compatible%with this monitor.%Please reconnect to a "
        "monitor%that supports 60Hz or VGA monitor.%To play on this monitor,%please restart from a New Game%using a empty"
        " memory card.@2%",
    "%%              @3YES@4      @5N O@6%%%@1Was the test screen displayed properly?@2%",
    "%%@1This playdata is for 50Hz display only%which is not compatible with this monitor.%Please reconnect to a "
        "monitor%that supports 50Hz.%To play on this monitor, please restart%from a New Game using a empty memory card.@2"
        "%",
};

static const char *kWarningSpanish[31] = {
    "%%%%@1Comprobando la unidad VM.%No retires la unidad VM.@2%",
    "%@1No hay una unidad VM conectada.%%Introduce una unidad VM en el puerto%de expansi\xa5\xaen 1, puerto de mando "
        "A.%%Necesitas un m\xa5\xf3nimo de 80 bloques de%memoria libres para guardar el juego.@2%",
    "%%%@1No hay suficiente memoria libre.%%Necesitas un m\xa5\xf3nimo de 80 bloques de%memoria libres para guardar "
        "el juego.@2%",
    "%            @3S\xa5\xf3@4      @5No@6%%%@1\xa5\xb6""Continuar sin la unidad VM?%%Ten en cuenta que sin ella,no%"
        "podr\xa5\xefs guardar ni cargar un juego.%\xa5\xb6Quieres continuar?@2%",
    "%@1No hay una unidad VM conectada.%%Introduce una unidad VM en el puerto%de expansi\xa5\xaen 1, puerto de mando "
        "A.%%Necesitas un m\xa5\xf3nimo de 80 bloques de%memoria libres para guardar el juego.@2%",
    "%%@1Guardando...%%Para evitar da\xa5\xa1""ar el archivo, no%apagues la consola ni retires la%unidad VM.@2%",
    "%%%%%@1El juego ha sido guardado.@2%",
    "%%%%%@1No se ha podido guardar el juego.@2%",
    "%%%@1No hay una unidad VM conectada.%%Introduce una VM en el puerto de%expansi\xa5\xaen 1, puerto de mando A.@2%",
    "%%@1Cargando...%%Para evitar da\xa5\xa1""ar el archivo, no%apagues la consola ni retires la%unidad VM.@2%",
    "%%%%%@1El juego ha sido cargado.@2%",
    "%%%%@1No se ha podido cargar el juego.%Intenta cargarlo de nuevo.@2%",
    "%%          @3S\xa5\xf3@4      @5No@6%%%@1No se ha encontrado un archivo%con un juego guardado.%\xa5\xb6""Comenzar"
        " un juego nuevo?@2%",
    "%%%%@1La unidad VM no est\xa5\xef formateada.%Formatea la unidad VM en el%Men\xa5\xb2 Archivo.@2%",
    "%%%%%@1Se ha creado el archivo.@2%",
    "@1La unidad VM no est\xa5\xef formateada.%Formatea la VM desde el Men\xa5\xb2 Archivo.%%Si quieres guardar el "
        "juego ahora,%conecta una unidad VM formateada%en el puerto de expansi\xa5\xaen 1 del%mando A. Necesitas un m"
        "\xa5\xf3nimo de 80%bloques de memoria libres para guardar.@2%",
    "%%%@1El archivo seleccionado contiene datos%del DISCO ^.Por favor, pulsa el bot\xa5\xaen%Open en tu Dreamcast y "
        "cambia el disco%actual por el DISCO ^.@2%",
    "%%@1Creando archivo.%%Para evitar da\xa5\xa1""ar el archivo, no%apagues la consola ni retires la%unidad VM.@2%",
    "%               @3S\xa5\xf3@4      @5No@6%%@1Esta unidad VM no es la misma de%antes. Introduce la VM que estabas"
        "%usando anteriormente.%Si guardas el juego ahora, reemplazar\xa5\xefs%el contenido de esta unidad VM.%%\xa5\xb6"
        "Continuar?@2%",
    "%%%@3S\xa5\xf3@4      @5No@6%%",
    "%%@1Para comenzar un juego nuevo, necesitas%el DISCO 1. Pulsa el bot\xa5\xaen Open de tu%%Dreamcast y cambia el "
        "disco actual por%el DISCO 1.@2%",
    "%%@1La modalidad de juego +70 Person%Free Battle+ est\xa5\xef en el DISCO 3.%%Pulsa el bot\xa5\xaen Open de la "
        "consola%y cambia el Disco actual por el DISCO 3.@2%",
    "%%           @3S\xa5\xf3@4      @5No@6%%%@1\xa5\xb6Volver a la pantalla del t\xa5\xf3tulo%sin guardar el archivo"
        " +Cleared%Game File+?@2%",
    "%%@1No puedes comenzar un juego desde el%archivo +Cleared Game File+.Selecciona%otro archivo o selecciona +New "
        "Game+%desde el men\xa5\xb2 principal.@2%",
    "%%@1Cargando el +Resume File+.%%Para evitar da\xa5\xa1""ar el archivo, no%apagues la consola ni retires la%"
        "unidad VM.@2%",
    "%%%@1No se ha podido cargar el +Resume%File+. Intent\xa5\xefndolo de nuevo.@2%",
    "%%%%@1No se ha podido guardar.%%Intent\xa5\xefndolo de nuevo.@2%",
    "%%%%@1No se ha podido crear un archivo nuevo.%%Intent\xa5\xefndolo de nuevo.@2%",
    "%@1Este juego guardado est\xa5\xef configurado%a 60 hz. y no es compatible con este%televisor. Por favor, "
        "conecta un%televisor compatible con 60 hz. o un%monitor VGA. Si quieres jugar con este%televisor, tienes que "
        "comenzar un juego%nuevo con una unidad VM sin un archivo%de Shenmue para 60 hz.@2%",
    "%%             @3S\xa5\xf3@4      @5No@6%%%@1\xa5\xb6Se mostr\xa5\xae la pantalla correctamente?@2%",
    "%@1Este juego guardado est\xa5\xef configurado%a 50 hz. y no es compatible con este%televisor. Por favor, "
        "conecta un%televisor compatible con 50 hz.%Si quieres jugar con este televisor,%tienes que comenzar un juego "
        "nuevo%con una unidad VM sin un archivo%de Shenmue para 50 hz.@2%",
};

static const char *kWarningGerman[31] = {
    "%%%%@1Das VM wird \xa5\xa7""berpr\xa5\xa7""ft.%Bitte das VM nicht entfernen.@2%",
    "%@1Es ist kein VM vorhanden.%%Bitte VM in Slot 1,%Anschluss A einf\xa5\xa7gen.%%Zur Spielespeicherung werden "
        "mind.%80 freie Speicherbl\xa5\xa5""cke ben\xa5\xa5tigt.@2%",
    "%%@1Es ist nicht gen\xa5\xa7gend Speicherraum%vorhanden.%%Zur Speicherung werden mind.%80 freie Speicherbl"
        "\xa5\xa5""cke ben\xa5\xa5tigt.@2%",
    "%              @3Ja@4      @5Nein@6%%%@1Soll das Spiel ohne VM begonnen werden?%%Bitte beachten Sie, dass das "
        "Speichern/%Laden des Spiels ohne VM unm\xa5\xa5glich ist.%Fortfahren?@2%",
    "%@1Es ist kein VM vorhanden.%%Bitte ein VM in Slot 1,%Anschluss A einf\xa5\xa7gen.%%Zur Speicherung werden mind."
        "%80 freie Speicherbl\xa5\xa5""cke ben\xa5\xa5tigt.@2%",
    "%%@1Speichervorgang...%%Um eine Besch\xa5\xa3""digung der Daten%zu vermeiden, bitte weder Dreamcast%abschalten, "
        "noch das VM entfernen.@2%",
    "%%%%%@1Speicherung des Spiels erfolgreich.@2%",
    "%%%%%@1Speicherung war nicht erfolgreich.@2%",
    "%%%@1Es ist kein VM vorhanden.%%Bitte ein VM in Slot 1,%Anschluss A einf\xa5\xa7gen.@2%",
    "%%@1Ladevorgang...%%Um eine Besch\xa5\xa3""digung der Daten%zu vermeiden, bitte weder Dreamcast%abschalten, noch"
        " das VM entfernen.@2%",
    "%%%%%@1Ladung des Spiels erfolgreich.@2%",
    "%%%%@1Ladung nicht erfolgreich.%Bitte versuchen Sie, erneut zu laden.@2%",
    "%%         @3Ja@4      @5Nein@6%%%@1Die gespeicherten Daten sind%unauffindbar. Soll ein neues%Spiel begonnen "
        "werden?@2%",
    "%%%%@1Dieses VM ist nicht formattiert.%Bitte VM im Datei-Men\xa5\xa7 formattieren.@2%",
    "%%%%%@1Die Datei wurde kreiert.@2%",
    "@1Dieses VM ist nicht formattiert.%Bitte VM im Datei-Men\xa5\xa7 format-%tieren. Zur Speicherung bitte ein%"
        "formattiertes VM in Slot 1,%Anschluss A einstecken.%%Zur Speicherung werden mind. 80%freie Speicherbl\xa5\xa5""cke"
        " ben\xa5\xa5tigt.@2%",
    "%%%@1Die gew\xa5\xa3hlte Datei bezieht sich%auf DISC ^.%%Bitte Open-Taste dr\xa5\xa7""cken und die%vorhandene "
        "Disk mit DISC ^ ersetzen.@2%",
    "%%@1Datei wird kreiert.%%Um eine Besch\xa5\xa3""digung der Daten%zu vermeiden, bitte weder Dreamcast%abschalten,"
        " noch das VM entfernen.@2%",
    "%           @3Ja@4      @5Nein@6%%@1Dieses VM entspricht nicht dem%vorher benutzten VM. Bitte stecken%Sie das "
        "entsprechende VM ein.%Wenn Sie jetzt speichern, werden%die auf diesem VM befindlichen%Daten \xa5\xa7"
        "berschrieben.%Fortfahren?@2%",
    "%%%@3Ja@4      @5Nein@6%%",
    "%%@1Ein neues Spiel kann nur mit%DISC 1 begonnen werden.%%Bitte Open-Taste dr\xa5\xa7""cken und die%vorhandene "
        "Disk mit DISC 1 ersetzen.@2%",
    "%%@1Der +70 Person Free Battle+-Modus%steht mit DISC 3 im Zusammenhang.%%Bitte Open-Taste dr\xa5\xa7""cken und "
        "die%vorhandene Disk mit DISC 3 ersetzen.@2%",
    "%%         @3Ja@4      @5Nein@6%%%@1Ohne Speicherung der%+Cleared Game File+%zur Titelseite zur\xa5\xa7""ckkehren?"
        "@2%",
    "%%@1Spiel kann nicht von der%+Cleared Game File+ begonnen%werden. W\xa5\xa3hlen Sie eine andere%Spieldatei oder "
        "+New Game+ im%Startmen\xa5\xa7.@2%",
    "%%@1Ladung der +Resume File+.%%Um eine Besch\xa5\xa3""digung der Spieldaten%zu vermeiden, bitte weder Dreamcast%"
        "abschalten, noch VM entfernen.@2%",
    "%%%@1Ladung der +Resume File+%%erfolglos. Erneuter Versuch.@2%",
    "%%%%@1Speicherungsversuch war erfolglos.%%Erneuter Versuch.@2%",
    "%%%%@1Aufstellung neuer Datei erfolglos.%%Erneuter Versuch.@2%",
    "@1Diese Spieldaten sind nur mit 60Hz-Bild-%frequenz kompatibel.%Sie sind mit diesem Bildschirm nicht%kompatibel."
        "%Bitte w\xa5\xa3hlen Sie den Modus, der eine%60Hz-Bildfrequenz erm\xa5\xa5glicht oder%w\xa5\xa3hlen Sie einen "
        "VGA-Bildschirm.%Um diesen Bildschirm zu benutzen,%m\xa5\xa7ssen Sie mit einem leeren VM wieder%bei +New Game+ "
        "beginnen.@2%",
    "%%            @3Ja@4      @5Nein@6%%%@1Konnten Sie das Testbild problemlos%auf Ihrem Bildschirm erkennen?@2%",
    "@1Diese Spieldaten sind nur mit 50Hz-Bild-%frequenz Kompatibel.%Sie sind mit diesem Bildschirm nicht%kompatibel."
        "%Bitte w\xa5\xa3hlen Sie den Modus, der eine%50Hz-Bildfrequenz erm\xa5\xa5glicht.%Um diesen Bildschirm zu "
        "benutzen,%m\xa5\xa7ssen Sie mit einem leeren VM wieder%bei +New Game+ beginnen.@2%",
};

static const char *kWarningFrench[31] = {
    "%%%%@1V\xa5\xcbrification du VM.%Ne pas retirer le VM.@2%",
    "%@1Aucun VM trouv\xa5\xcb.%%Ins\xa5\xcbrez un VM dans le port%d'extension 1 du port de commande A.%%Il vous faut"
        " au moins 80 blocs de m\xa5\xcbmoire%libres pour enregistrer le jeu.@2%",
    "%%%@1Blocs libres insuffisants.%%Il vous faut au moins 80 blocs de m\xa5\xcbmoire%libres pour enregistrer le "
        "jeu.@2%",
    "%             @3Oui@4      @5Non@6%%%@1Commencer un jeu sans VM ?%%Il ne sera pas possible de sauvegarder%ou de "
        "charger un jeu sans VM.%Continuer ?@2%",
    "%@1Aucun VM trouv\xa5\xcb.%%Ins\xa5\xcbrez un VM dans le port%d'extension 1 du port de commande A.%%Il vous faut"
        " au moins 80 blocs de m\xa5\xcbmoire%libres pour enregistrer le jeu.@2%",
    "%%@1En cours de sauvegarde...%%Ne pas mettre la Dreamcast hors tension,%et ne pas retirer le VM.@2%",
    "%%%%%@1Le jeu a \xa5\xcbt\xa5\xcb sauvegard\xa5\xcb.@2%",
    "%%%%%@1\xa5\xe2""chec de la sauvegarde.@2%",
    "%%%@1Aucun VM trouv\xa5\xcb.%%Ins\xa5\xcbrez un VM dans le port%d'extension 1 du port de commande A.@2%",
    "%%@1Chargement...%%Ne pas mettre la Dreamcast hors%tension, et ne pas retirer le VM.@2%",
    "%%%%%@1Chargement termin\xa5\xcb.@2%",
    "%%%%@1Impossible de charger le jeu.%R\xa5\xcb""essayez.@2%",
    "%%              @3Oui@4      @5Non@6%%%@1Impossible de trouver le jeu sauvegard\xa5\xcb.%Commencer un nouveau "
        "jeu ?@2%",
    "%%%%@1Ce VM n'est pas format\xa5\xcb.%Formatez le VM en utilisant le menu%+Fichier+.@2%",
    "%%%%%@1Cr\xa5\xcb""ation du fichier termin\xa5\xcb""e.@2%",
    "@1Ce VM n'est pas format\xa5\xcb.%Formatez le VM en utilisant le menu%+Fichier+. Pour sauvegarder, ins\xa5\xcb"
        "rez%un VM format\xa5\xcb dans le port d'extension%1 du port de commande A. Il vous faut%au moins 80 blocs de m"
        "\xa5\xcbmoire libres%pour enregistrer le jeu.@2%",
    "%%%@1Le fichier s\xa5\xcblectionn\xa5\xcb est pour le%disque ^.Appuyez sur le bouton%+OPEN+ et remplacez le "
        "disque actuel%par le disque ^.@2%",
    "%%@1Cr\xa5\xcb""ation du fichier...%%Ne pas mettre la Dreamcast hors tension,%et ne pas retirer le VM.@2%",
    "%             @3Oui@4      @5Non@6%%@1Ce VM n'est pas celui qui a servi%la derni\xa5\xccre fois. Ins\xa5\xcbrez "
        "le m\xa5\xceme VM%que la derni\xa5\xccre fois.%Les donn\xa5\xcb""es sur ce VM seront \xa5\xcb""cras\xa5\xcb""es%"
        "si vous sauvegardez le jeu maintenant.%%Continuer ?@2%",
    "%%%@3Oui@4      @5Non@6%%",
    "%%@1Vous pouvez seulement commencer un%nouveau jeu \xa5\xc8 partir du disque 1.%%Appuyez sur le bouton +OPEN+ et"
        " remplacez%le disque actuel par le disque 1.@2%",
    "%%@1Le mode +70 Person Free Battle+%est seulement disponible sur le disque 3.%%Appuyez sur le bouton +OPEN+ et "
        "remplacez%le disque actuel par le disque 3.@2%",
    "%%          @3Oui@4      @5Non@6%%%@1Retourner \xa5\xc8 l'\xa5\xcb""cran du titre sans%sauvegarder le fichier%"
        "+Cleared Game File+?@2%",
    "%%@1Impossible de lancer un jeu \xa5\xc8 partir d'un%fichier +Cleared Game File+.%S\xa5\xcblectionnez un%autre "
        "fichier ou s\xa5\xcblectionnez%+Nouveau jeu+ sur le menu principal.@2%",
    "%%@1Chargement du fichier +Resume File+.%%Ne pas mettre la Dreamcast hors tension,%et ne pas retirer le VM.@2%",
    "%%%@1Impossible de charger le fichier%+Resume File+.%%Deuxi\xa5\xccme essai en cours...@2%",
    "%%%%@1\xa5\xe2""chec de la sauvegarde.%%Deuxi\xa5\xccme essai en cours...@2%",
    "%%%%@1Impossible de cr\xa5\xcb""er un nouveau fichier.%%Deuxi\xa5\xccme essai en cours...@2%",
    "%@1Ces donn\xa5\xcb""es sont pour l'affichage en%mode 60Hz. Impossible de l'afficher sur ce%moniteur. Veuillez "
        "recommencer avec%un moniteur compatible 60Hz ou un%moniteur VGA.%Si vous voulez utiliser ce moniteur,%il faut "
        "recommencer en s\xa5\xcblectionnant%+New Game+ avec un VM vide.@2%",
    "%%          @3Oui@4      @5Non@6%%%@1Est-ce que l'\xa5\xcb""cran d'essai \xa5\xcbtait%affich\xa5\xcb "
        "correctement ?@2%",
    "%@1Ces donn\xa5\xcb""es sont pour l'affichage en mode%50Hz. Impossible de l'afficher sur ce%moniteur. Veuillez "
        "recommencer avec un%moniteur compatible 50Hz.%Si vous voulez utiliser ce%moniteur, il faut%recommencer en s"
        "\xa5\xcblectionnant%+New Game+ avec un VM vide.@2%",
};

#elif !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_WARN_OWNER)
SHEN_INLINE SHEN_CONSTEXPR const char *kLegacySavingMessages[28] = {"%%%%@1Now checking the memory card.%Do not remove the memory card.@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A."
    "%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%%@1There is not enough%free memory blocks available.%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%              @3YES@4      @5N O@6%%%@1Start a game without a memory card?%"
    "%Note that saving or loading of game data%is not possible without a memory card.%Continue?@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A."
    "%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%%@1Now Saving.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%%%%%@1Game save is complete.@2%", "%%%%%@1Attempt to save game unsuccessful.@2%",
    "%%%@1No memory card is inserted.%%Insert a memory card into%Expansion Socket 1 of Control Port A.@2%",
    "%%@1Now loading.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%%%%%@1Game load is complete.@2%", "%%%%@1Attempt to load game unsuccessful.%Retry loading of the game file.@2%",
    "%%        @3YES@4      @5N O@6%%%@1Unable to locate saved file.%Start a new game?@2%",
    "%%%%@1This memory card has not been formatted.%Format the memory card from the File Menu.@2%", "%%%%%@1The file has been created.@2%",
    "@1This memory card has not been formatted.%Format the memory card from the File Menu.%%To save now,%insert a formatted memory card into"
    "%Expansion Socket 1 of Control Port A.%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%%%@1The selected file is data from DISC ^.%%Press the Open Button on the Dreamcast and%replace the current disc with DISC ^.@2%",
    "%%@1Creating file.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%           @3YES@4      @5N O@6%%@1This memory card is different from%the one previously used. Insert the"
    "%previously used memory card.%Saving the game at this time will%cause the contents of this memory%card to be overwritten.%Continue?@2%",
    "%%%@3YES@4      @5N O@6%%",
    "%%@1A new game can only%be started from DISC 1.%%Press the Open Button%on the Dreamcast and%replace the current disc with DISC 1.@2%",
    "%%@1The [70 Person Free Battle] is a mode%specific to DISC 3.%%Press the Open Button on the Dreamcast and%replace the current disc with DISC 3.@2%",
    "%%         @3YES@4      @5N O@6%%%@1Return to title screen without%saving the [Cleared Game File]?@2%",
    "%%@1A game cannot be started%from [Cleared Game File].%%Select another game file%or select [New Game]%from the Start Menu.@2%",
    "%%@1Loading the [Resume File].%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%%%@1Attempt to load%the [Resume File] unsuccessful.%%Retrying.@2%", "%%%%@1Attempt to save unsuccessful.%%Retrying.@2%",
    "%%%%@1Attempt to create new file unsuccessful.%%Retrying.@2%"};
#endif

#if defined(SHENMUE_S1_SHC)
extern const int8_t kWarningLineWidthBuckets[];
#else
extern const int8_t kWarningLineWidthBuckets[42];
#endif

enum { kWarningShowColour = 0x76000000U };

extern int32_t g_warningState;
extern int32_t g_warningMessageIndex;
extern int32_t g_warningChoiceOrDisc;
extern const char *g_warningMessage;
extern uint32_t g_warningShowColour;
extern uint32_t g_warningTargetColour;
extern uint32_t g_warningPackedColour;
extern int32_t g_warningLineBaseX;
extern int16_t g_warningSurfaces[10];
extern int16_t g_warningLineWidths[10];
extern int16_t g_warningPanelX[3];
extern int16_t g_warningPanelY[3];
extern int16_t g_warningPanelWidth[3];
extern int16_t g_warningPanelHeight[3];

void WARN_Callback(TaskData *taskData);
void WRN_CtrlWarning_Enqueue();
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void WRN_SetMessage(int32_t message, int32_t choiceOrDisc);
uint32_t WARN_SetShowColour(uint32_t colour);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
enum { kWarningLineBreak = '0', kWarningGlyphWidth = 26, kWarningTextEncoding = 1 };
#else
enum { kWarningLineBreak = '%', kWarningGlyphWidth = 14, kWarningTextEncoding = 0 };
#endif
#endif

#endif
