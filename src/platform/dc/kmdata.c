#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

KMTEXTURERENDERPARAM kmiTextureRenderParam;
KMDWORD **kmiCurrentVertexBuff;
KMDWORD **kmiDstVertexBuffer;
KMDWORD kmiCurrentListType;
KMSYSTEMCONFIG kmiSystemConfig;
KMDWORD **kmiVertexBuff;
KMCURRENTLISTSTATE kmiCurrentListState;
KMDWORD kmiBorderColor;
volatile KMDEVICEEXTENSION kmiDeviceExtension;

#endif
