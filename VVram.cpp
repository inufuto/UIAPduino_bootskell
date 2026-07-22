#include "VVram.h"
#include "Chars.h"
#include "Sprite.h"
#include "Vram.h"
#include "Sound.h"

byte VVramBack[VVramWidth * VVramHeight];
byte VVramFront[VVramWidth * VVramHeight];

word VVramOffset(byte x, byte y)
{
    return y * VVramWidth + x;
}

ptr<byte>  VPut2S(ptr<byte> pVVram, constptr<byte> pChars)
{
    repeat (2) {
        repeat (2) {
            *pVVram++ = *pChars++;
        }
        pVVram += VVramWidth - 2;
    }
    return pVVram + 2 - VVramWidth * 2;
}


ptr<byte> VPut2C(ptr<byte> pVVram, byte c)
{
    repeat (2) {
        repeat (2) {
            *pVVram++ = c++;
        }
        pVVram += VVramWidth - 2;
    }
    return pVVram + 2 - VVramWidth * 2;
}


void DrawAll()
{
    VVramBackToFront();
    DrawSprites();
    VVramToVram();
}

void DrawFence()
{
    auto pUpper = VVramBack;
    auto pLower = VVramBack + VVramWidth * (VVramHeight - 1);
    repeat (VVramWidth) {
        *pUpper++ = Char_Fence;
        *pLower++ = Char_Fence + 1;
    }
}