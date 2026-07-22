#include "Stage.h"
#include "Stages.h"
#include "Main.h"
#include "Vram.h"
#include "Sprite.h"
#include "Chars.h"
#include "CopyMemory.h"
#include "Status.h"
#include "Movable.h"
#include "Man.h"
#include "Block.h"
#include "Monster.h"
#include "Point.h"
#include "VVram.h"

constexpr byte MapSize = MapWidth / 4 * MapHeight;

constptr<Stage> pStage;
byte CellMap[MapSize];

static const byte CellChars[] = {
    Char_Logo, Char_Logo, Char_Logo, Char_Logo, 
    Char_Block + 0, Char_Block + 1, Char_Block + 2, Char_Block + 3,
    Char_Wall + 0, Char_Wall + 1, Char_Wall + 2, Char_Wall + 3,
};


void InitStage() 
{
    {
        byte i = 0;
        byte j = 0;
        auto p = Stages;
        while (i < CurrentStage) {
            ++p;
            ++i;
            ++j;
            if (j >= StageCount) {
                p = Stages;
                j = 0;
            }
        }
        pStage = p;
    }
    InitMonsters();
}


void InitTrying()
{
    CopyMemory(CellMap, pStage->bytes, MapSize);
    {
        byte i;
        StageTime = 60;
        i = pStage->enemyCount;
        do {
            StageTime += 30;
            --i;
        } while (i != 0);
    }
    HideAllSprites();
    ClearScreen();
    PrintStatus();
    {
        auto pBytes = CellMap;
        auto pVVram = VVramBack + VVramWidth * StageTop;
        repeat (MapHeight) {
            repeat (MapWidth / 4) {
                byte sourceByte;
                sourceByte = *pBytes;
                repeat (4) {
                    byte b;
                    b = sourceByte & Cell_Mask;
                    pVVram = VPut2S(pVVram, CellChars + (b << 2));
                    sourceByte >>= 2;
                }
                ++pBytes;
            }
            pVVram += VVramWidth * 2 - MapWidth * 2;
        }
    }
    InitMan();
    InitBlocks();
    StartMonsters();
    InitPoints();
    DrawFence();
    DrawAll();
}


static ptr<byte> CellMapPtr(byte x, byte y)
{
    return CellMap + (((y << 1) + y) + (x >> 2));
}

byte GetCell(byte x, byte y)
{
    byte xMod, b;
    if (x >= MapWidth || y >= MapHeight) return Cell_Wall;
    b = *CellMapPtr(x, y);
    xMod = x & 3;
    if (xMod != 0) {
        do {
            b >>= 2;
            --xMod;
        } while (xMod != 0);
    }
    return b & Cell_Mask;
}


void SetCell(byte x, byte y, byte b)
{
    byte yy;
    yy = y << 1;
    VPut2S(VVramBack + VVramOffset(x << 1, yy + StageTop), CellChars + (b << 2));
    {
        ptr<byte> pMap;
        byte xMod, mask;
        pMap = CellMapPtr(x, y);
        mask = 0xfc;
        xMod = x & 3;
        if (xMod != 0) {
            do {
                b <<= 2;
                mask = (mask << 2) | 3;
                --xMod;
            } while (xMod != 0);
        }
        *pMap = (*pMap & mask) | b;
    }
}
