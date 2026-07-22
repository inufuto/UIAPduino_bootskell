#include <string.h>
#include "Vram.h"

constexpr byte VVramWidth = 24;
constexpr byte VVramHeight = 16;
constexpr byte StageTop = 1;

extern byte VVramBack[];
extern byte VVramFront[];

inline void VVramBackToFront()
{
    memcpy(VVramFront, VVramBack, VVramWidth * VVramHeight);
}
extern word VVramOffset(byte x, byte y);

extern ptr<byte> VPut2S(ptr<byte> pVVram, constptr<byte> pChars);
extern ptr<byte> VPut2C(ptr<byte> pVVram, byte c);
extern void DrawAll();
extern void DrawFence();