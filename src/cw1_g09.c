
#include <stdio.h>

int main(void)
{
    double loan_amount;
    double loan_fee;
    double total_repayment;
    double fee_rate;
    double late_fee;

    int repayment_period;
    int days_late;

    printf("====================================\n");
    printf("       PHONE LOAN CHARGE CALCULATOR\n");
    printf("====================================\n");

    /* Enter and validate loan amount */
    printf("\nEnter loan amount (UGX): ");

    if (scanf("%lf", &loan_amount) != 1)
    {
        printf("Invalid loan amount.\n");
        printf("Do not calculate or print a receipt.\n");
        return 0;
    }

    if (loan_amount < 1000 ||
        loan_amount > 1000000 ||
        loan_amount != (long long)loan_amount)
    {
        printf("Invalid loan amount.\n");
        printf("Enter a whole number from UGX 1,000 to UGX 1,000,000.\n");
        printf("Do not calculate or print a receipt.\n");
        return 0;
    }

    /* Enter and validate repayment period */
    printf("Enter repayment period (7, 14 or 30 days): ");

    if (scanf("%d", &repayment_period) != 1)
    {
        printf("Invalid repayment period code.\n");
        printf("Do not calculate or print a receipt.\n");
        return 0;
    }

    if (repayment_period == 7)
    {
        fee_rate = 0.05;
    }
    else if (repayment_period == 14)
    {
        fee_rate = 0.09;
    }
    else if (repayment_period == 30)
    {
        fee_rate = 0.15;
    }
    else
    {
        printf("Invalid repayment period code.\n");
        printf("It must be 7, 14 or 30.\n");
        printf("Do not calculate or print a receipt.\n");
        return 0;
    }

    /* Enter and validate days late */
    printf("Enter number of days late: ");

    if (scanf("%d", &days_late) != 1)
    {
        printf("Invalid days late.\n");
        printf("Do not calculate or print a receipt.\n");
        return 0;
    }

    if (days_late < 0 || days_late > 90)
    {
        printf("Invalid days late.\n");
        printf("Enter a whole number from 0 to 90.\n");
        printf("Do not calculate or print a receipt.\n");
        return 0;
    }

    /* Determine late fee */
    if (days_late == 0)
    {
        late_fee = 0;
    }
    else if (days_late <= 7)
    {
        late_fee = 2000;
    }
    else if (days_late <= 30)
    {
        late_fee = 5000;
    }
    else
    {
        late_fee = 10000;
    }

    /* Calculate loan fee and total repayment */
    loan_fee = loan_amount * fee_rate;
    total_repayment = loan_amount + loan_fee + late_fee;

    /* Display receipt */
    printf("\n====================================\n");
    printf("          LOAN REPAYMENT RECEIPT\n");
    printf("====================================\n");

    printf("Loan amount:       UGX %.2f\n", loan_amount);
    printf("Repayment period:  %d days\n", repayment_period);
    printf("Loan fee rate:     %.0f%%\n", fee_rate * 100);
    printf("Loan fee:          UGX %.2f\n", loan_fee);
    printf("Days late:         %d\n", days_late);
    printf("Late fee:          UGX %.2f\n", late_fee);

    printf("------------------------------------\n");
    printf("TOTAL TO REPAY:    UGX %.2f\n", total_repayment);
    printf("====================================\n");

    return 0;
}
