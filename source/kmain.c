
volatile int sum_result;
volatile int multiply_result;
volatile int subtract_result;

int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int multiply(int a, int b)
{
    return a * b;
}

int subtract(int a, int b)
{
    return a - b;
}

void kmain(void)
{
    sum_result = sum_of_three(10, 20, 30);
    multiply_result = multiply(6, 7);
    subtract_result = subtract(50, 15);
}

