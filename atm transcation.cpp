#include <stdio.h>
#include <limits.h>

#define SIZE 4

int denominations[SIZE] = {2000, 500, 200, 100};
int notes[SIZE] = {5, 10, 20, 30}; 

int balance = 5000;
int PIN = 1234;

//  Authentication
int authenticate() {
    int entered, attempts = 3;
    while (attempts--) {
        printf("Enter PIN: ");
        scanf("%d", &entered);
        if (entered == PIN)
            return 1;
        printf("Wrong PIN! Attempts left: %d\n", attempts);
    }
    return 0;
}

//  Balance
void checkBalance() {
    printf("Balance: ?%d\n", balance);
}

//  Deposit
void deposit() {
    int amt;
    printf("Enter amount to deposit: ");
    scanf("%d", &amt);
    balance += amt;
    printf("Deposit successful!\n");
}

//  GREEDY WITHDRAW
int greedyWithdraw(int amount, int used[]) {
    int temp = amount;

    for (int i = 0; i < SIZE; i++) {
        int take = temp / denominations[i];
        if (take > notes[i]) take = notes[i];

        used[i] = take;
        temp -= take * denominations[i];
    }

    return temp == 0;
}

//  DP WITHDRAW 
int dpWithdraw(int amount, int used[]) {
    int dp[amount + 1];
    int last[amount + 1];

    for (int i = 0; i <= amount; i++) {
        dp[i] = INT_MAX;
        last[i] = -1;
    }

    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (denominations[j] <= i && dp[i - denominations[j]] != INT_MAX &&
                dp[i - denominations[j]] + 1 < dp[i]) {

                dp[i] = dp[i - denominations[j]] + 1;
                last[i] = j;
            }
        }
    }

    if (dp[amount] == INT_MAX)
        return 0;

    while (amount > 0) {
        int idx = last[amount];
        used[idx]++;
        amount -= denominations[idx];
    }

    return 1;
}

//  Withdraw
void withdraw() {
    int amount, choice;
    printf("Enter amount: ");
    scanf("%d", &amount);

    if (amount > balance) {
        printf("Insufficient balance!\n");
        return;
    }

    int used[SIZE] = {0};

    printf("\n1. Greedy\n2. Dynamic Programming\nChoose method: ");
    scanf("%d", &choice);

    int success = 0;

    if (choice == 1)
        success = greedyWithdraw(amount, used);
    else if (choice == 2)
        success = dpWithdraw(amount, used);
    else {
        printf("Invalid choice!\n");
        return;
    }

    if (!success) {
        printf("Cannot dispense exact amount!\n");
        return;
    }

   
    for (int i = 0; i < SIZE; i++) {
        if (used[i] > notes[i]) {
            printf("ATM lacks sufficient notes!\n");
            return;
        }
    }


    for (int i = 0; i < SIZE; i++) {
        notes[i] -= used[i];
    }

    balance -= amount;

    printf("\nCollect cash:\n");
    for (int i = 0; i < SIZE; i++) {
        if (used[i] > 0)
            printf("%d x %d\n", denominations[i], used[i]);
    }

    printf("Withdrawal successful!\n");
}


int main() {

    if (!authenticate()) {
        printf("Card blocked!\n");
        return 0;
    }

    int choice;

    do {
        printf("\n===== ATM MENU =====\n");
        printf("1. Check Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: checkBalance(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: printf("Thank you!\n"); break;
            default: printf("Invalid option!\n");
        }

    } while (choice != 4);

    return 0;
}
