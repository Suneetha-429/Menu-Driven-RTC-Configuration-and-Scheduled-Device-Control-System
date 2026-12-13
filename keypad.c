/*
 * FILE: keypad.c
 * PURPOSE: Reads input from a 4x4 matrix keypad connected to LPC214x.
 * ROW CONNECTIONS: P1.16-P1.19 (configured as outputs).
 * COLUMN CONNECTIONS: P1.20-P1.23 (configured as inputs).
 * The keypad_getkey() function returns the pressed character, or 0 if
 * no key is pressed. It waits for the pressed key to be released.
 */

#include <LPC214x.h>
#include "keypad.h"

#define ROW_MASK (0x0FU << 16) /* P1.16-P1.19 */
#define COL_MASK (0x0FU << 20) /* P1.20-P1.23 */

static const char keymap[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

/* Small software delay used for keypad signal settling and debounce. */
static void short_delay(void)
{
    volatile unsigned int i;
    for (i = 0; i < 3000; i++);
}

/* Configure keypad rows as outputs and columns as inputs. */
void keypad_init(void)
{
    FIO1DIR |= ROW_MASK;       /* Rows are outputs */
    FIO1DIR &= ~COL_MASK;      /* Columns are inputs */
    FIO1SET = ROW_MASK;        /* All rows idle HIGH */
}

/* Scan each row and return the character at the detected row/column. */
char keypad_getkey(void)
{
    unsigned int row, col;
    unsigned int columns;

    /* Activate one row at a time and inspect all four column inputs. */
    for (row = 0; row < 4; row++)
    {
        FIO1SET = ROW_MASK;
        FIO1CLR = (1U << (16 + row));
        short_delay();

        columns = (FIO1PIN >> 20) & 0x0F; /* Read the four column pins. */

        for (col = 0; col < 4; col++)
        {
            if ((columns & (1U << col)) == 0)
            {
                short_delay();
                columns = (FIO1PIN >> 20) & 0x0F;

                if ((columns & (1U << col)) == 0)
                {
                    while ((((FIO1PIN >> 20) & 0x0F) &
                             (1U << col)) == 0)
                    {
                        /* Wait for key release */
                    }

                    FIO1SET = ROW_MASK;
                    return keymap[row][col];
                }
            }
        }
    }

    FIO1SET = ROW_MASK;
    return 0;
}
