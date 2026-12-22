#include <stdio.h>
#include <stdlib.h>

struct Customer
{
    int id;
    long long arrival, service, start, finish;
    struct Customer *next;
};

struct Counter
{
    struct Customer *front, *rear;
    int count;
    long long available, busy;
};

int main()
{
    int k, n, i, j, chosen;
    long long arrival, service;
    long long totalWait = 0, firstArrival = 0, lastFinish = 0;
    long long peak = 0, peakTime = 0;

    struct Counter *c;

    printf("BANK / HOSPITAL MULTI-COUNTER QUEUE SIMULATOR\n");

    printf("Enter number of counters (1-50): ");
    if (scanf("%d", &k) != 1 || k < 1 || k > 50)
    {
        printf("Invalid number of counters!\n");
        return 1;
    }

    printf("Enter number of customers (1-10000): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 10000)
    {
        printf("Invalid number of customers!\n");
        return 1;
    }

    // Dynamic memory allocation for counters
    c = (struct Counter *)calloc(k, sizeof(struct Counter));

    if (c == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nCustomer %d arrival time: ", i + 1);
        if (scanf("%lld", &arrival) != 1 || arrival < 0)
            goto error;

        printf("Customer %d service time: ", i + 1);
        if (scanf("%lld", &service) != 1 || service < 0)
            goto error;

        if (i > 0 && arrival < firstArrival)
            goto error;

        if (i == 0)
            firstArrival = arrival;

        // Find the earliest available counter
        chosen = 0;

        for (j = 1; j < k; j++)
        {
            if (c[j].available < c[chosen].available)
                chosen = j;
        }

        // Calculate service start and finish time
        long long start = arrival;

        if (c[chosen].available > start)
            start = c[chosen].available;

        long long finish = start + service;
        long long wait = start - arrival;

        // Allocate memory for a new customer
        struct Customer *newNode;
        newNode = (struct Customer *)malloc(sizeof(struct Customer));

        if (newNode == NULL)
            goto error;

        newNode->id = i + 1;
        newNode->arrival = arrival;
        newNode->service = service;
        newNode->start = start;
        newNode->finish = finish;
        newNode->next = NULL;

        // Insert customer into counter queue
        if (c[chosen].rear == NULL)
        {
            c[chosen].front = newNode;
            c[chosen].rear = newNode;
        }
        else
        {
            c[chosen].rear->next = newNode;
            c[chosen].rear = newNode;
        }

        // Update counter details
        c[chosen].available = finish;
        c[chosen].busy += service;
        c[chosen].count++;

        totalWait += wait;

        if (finish > lastFinish)
            lastFinish = finish;

        printf("\nCustomer %d -> Counter %d\n", i + 1, chosen + 1);
        printf("Start Time: %lld\n", start);
        printf("Finish Time: %lld\n", finish);
        printf("Waiting Time: %lld\n", wait);
    }

    // Find peak waiting customers
    for (i = 0; i < k; i++)
    {
        struct Customer *p = c[i].front;

        while (p != NULL)
        {
            long long waiting = 0;

            for (j = 0; j < k; j++)
            {
                struct Customer *q = c[j].front;

                while (q != NULL)
                {
                    if (q->arrival <= p->arrival &&
                        q->arrival < q->start &&
                        q->start > p->arrival)
                    {
                        waiting++;
                    }

                    q = q->next;
                }
            }

            if (waiting > peak)
            {
                peak = waiting;
                peakTime = p->arrival;
            }

            p = p->next;
        }
    }

    // Display final summary
    printf("\n========== SUMMARY ==========\n");

    printf("Total Customers: %d\n", n);
    printf("Total Counters: %d\n", k);
    printf("Average Waiting Time: %.2f\n", (double)totalWait / n);

    long long duration = lastFinish - firstArrival;
    printf("Simulation Duration: %lld\n", duration);

    printf("\nCounter Utilization:\n");

    for (i = 0; i < k; i++)
    {
        double utilization = 0;

        if (duration > 0)
            utilization = (double)c[i].busy * 100 / duration;

        printf("Counter %d: Busy Time = %lld, Utilization = %.2f%%, Customers = %d\n",
               i + 1, c[i].busy, utilization, c[i].count);
    }

    printf("Peak Waiting Customers: %lld\n", peak);

    if (peak > 0)
        printf("Peak Waiting Time: %lld\n", peakTime);
    else
        printf("No customers waited.\n");

    goto cleanup;

error:
    printf("\nInvalid input or memory allocation error!\n");

cleanup:
    // Free all dynamically allocated memory
    for (i = 0; i < k; i++)
    {
        struct Customer *p = c[i].front;

        while (p != NULL)
        {
            struct Customer *temp = p;
            p = p->next;
            free(temp);
        }
    }

    free(c);

    return 0;
}
