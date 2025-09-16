#include "doomkeys.h"

#include "doomgeneric.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>


void DG_Init()
{
  // TODO
}


void DG_DrawFrame()
{
  // TODO
}

void DG_SleepMs(uint32_t ms)
{
  // TODO
}

uint32_t DG_GetTicksMs()
{
  // TODO
}

int DG_GetKey(int* pressed, unsigned char* doomKey)
{
  // TODO
}

void DG_SetWindowTitle(const char * title)
{
  // TODO
}

int main(int argc, char **argv)
{
    doomgeneric_Create(argc, argv);

    while(1)
    {
      doomgeneric_Tick(); 
    }

    return 0;
}
