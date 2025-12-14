#include <stdio.h>

int main()
{
    int data[12], rec[12];
    int d[7];
    int c1, c2, c4, c8, c, i;

    printf("Enter 7 data bits (d1 d2 d3 d4 d5 d6 d7):\n");
    for (i = 0; i < 7; i++)
        scanf("%d", &d[i]);

    // Place data bits in the 11-bit frame
    // (skip parity positions 1,2,4,8)
    data[3] = d[0];  // d1
    data[5] = d[1];  // d2
    data[6] = d[2];  // d3
    data[7] = d[3];  // d4
    data[9] = d[4];  // d5
    data[10] = d[5]; // d6
    data[11] = d[6]; // d7

    // Compute parity bits
    data[1] = data[3] ^ data[5] ^ data[7] ^ data[9] ^ data[11];  // p1
    data[2] = data[3] ^ data[6] ^ data[7] ^ data[10] ^ data[11]; // p2
    data[4] = data[5] ^ data[6] ^ data[7];                       // p4
    data[8] = data[9] ^ data[10] ^ data[11];                     // p8

    printf("\nEncoded 11-bit Hamming code: ");
    for (i = 1; i <= 11; i++)
        printf("%d", data[i]);

    printf("\n\nEnter received 11 bits:\n");
    for (i = 1; i <= 11; i++)
        scanf("%d", &rec[i]);

    // Compute error bit
    c1 = rec[1] ^ rec[3] ^ rec[5] ^ rec[7] ^ rec[9] ^ rec[11];
    c2 = rec[2] ^ rec[3] ^ rec[6] ^ rec[7] ^ rec[10] ^ rec[11];
    c4 = rec[4] ^ rec[5] ^ rec[6] ^ rec[7];
    c8 = rec[8] ^ rec[9] ^ rec[10] ^ rec[11];

    c = c8 * 8 + c4 * 4 + c2 * 2 + c1;

    if (c == 0)
    {
        printf("No error detected.\n");
    }
    else
    {
        printf("Error detected at bit position: %d\n", 12 - c);

        printf("\nReceived bits : ");
        for (i = 1; i <= 11; i++)
            printf("%d", rec[i]);

        // Correct the bit (1-based index)
        rec[c] ^= 1;

        printf("\nCorrected bits: ");
        for (i = 1; i <= 11; i++)
            printf("%d", rec[i]);
    }

    return 0;
}