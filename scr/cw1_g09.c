
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

/* ICT1202 Coursework One
   Group 9 - Case 14, Version B
   Power, Water and Solar Bills
*/

/* Named constants for electricity rates and fixed charges */
#define DOMESTIC_RATE 750
#define DOMESTIC_FIXED 3000

#define COMMERCIAL_RATE 650
#define COMMERCIAL_FIXED 10000

#define INDUSTRIAL_RATE 400
#define INDUSTRIAL_FIXED 50000

#define MIN_UNITS 0
#define MAX_UNITS 20000

/* Read and validate a whole number */
int readWholeNumber(long *number)
{
    char input[100];
    char *endPointer;

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    errno = 0;
    *number = strtol(input, &endPointer, 10);

    if (endPointer == input || errno == ERANGE)
        return 0;

    while (isspace((unsigned char)*endPointer))
        endPointer++;

    if (*endPointer != '\0')
        return 0;

    return 1;
}

/* Format money with commas */
void formatUGX(long long amount, char result[])
{
    char digits[30];
    int length, position = 0;

    snprintf(digits, sizeof(digits), "%lld", amount);
    length = 0;

    while (digits[length] != '\0')
        length++;

    for (int i = 0; i < length; i++)
    {
        result[position++] = digits[i];

        if ((length - i - 1) % 3 == 0 && i != length - 1)
            result[position++] = ',';
    }

    result[position] = '\0';
}

int main(void)
{
    long category, units;
    long rate, fixedCharge;
    long long energyCharge, totalBill;
    char categoryName[20];

    char energyText[40];
    char fixedText[40];
    char totalText[40];

    printf("========================================\n");
    printf("       POWER, WATER AND SOLAR BILLS\n");
    printf("========================================\n");
    printf("Client: Landlord\n");
    printf("Group: 9\n");
    printf("Case: 14, Version B\n");
    printf("----------------------------------------\n");

    /* Input 1: Customer category */
    printf("Enter customer category:\n");
    printf("1. Domestic\n");
    printf("2. Commercial\n");
    printf("3. Industrial\n");
    printf("Your choice: ");

    if (!readWholeNumber(&category) ||
        category < 1 || category > 3)
    {
        printf("\nRejected: Customer category must be 1, 2 or 3. "
               "No slip is printed.\n");
        return 1;
    }

    /* Select the correct rate and fixed monthly charge */
    switch (category)
    {
        case 1:
            rate = DOMESTIC_RATE;
            fixedCharge = DOMESTIC_FIXED;
            snprintf(categoryName, sizeof(categoryName), "Domestic");
            break;

        case 2:
            rate = COMMERCIAL_RATE;
            fixedCharge = COMMERCIAL_FIXED;
            snprintf(categoryName, sizeof(categoryName), "Commercial");
            break;

        case 3:
            rate = INDUSTRIAL_RATE;
            fixedCharge = INDUSTRIAL_FIXED;
            snprintf(categoryName, sizeof(categoryName), "Industrial");
            break;

        default:
            return 1;
    }

    /* Input 2: Units used */
    printf("Enter units used (kWh): ");

    if (!readWholeNumber(&units) ||
        units < MIN_UNITS || units > MAX_UNITS)
    {
        printf("\nRejected: Units used must be a whole number "
               "from 0 to 20,000 kWh. No slip is printed.\n");
        return 1;
    }

    /* Calculate the bill */
    energyCharge = (long long)units * rate;
    totalBill = energyCharge + fixedCharge;

    /* Format amounts in UGX */
    formatUGX(energyCharge, energyText);
    formatUGX(fixedCharge, fixedText);
    formatUGX(totalBill, totalText);

    /* Print the bill receipt */
    printf("\n\n========================================\n");
    printf("              MONTHLY BILL\n");
    printf("========================================\n");
    printf("Client: Landlord\n");
    printf("Group: 9\n");
    printf("----------------------------------------\n");
    printf("Customer category : %s\n", categoryName);
    printf("Units used        : %ld kWh\n", units);
    printf("Rate per unit     : UGX %ld\n", rate);
    printf("----------------------------------------\n");
    printf("Energy charge     : UGX %s\n", energyText);
    printf("Fixed monthly fee : UGX %s\n", fixedText);
    printf("----------------------------------------\n");
    printf("TOTAL BILL        : UGX %s\n", totalText);
    printf("========================================\n");
    printf("Thank you for using our billing service.\n");
    printf("========================================\n");

    return 0;
}
