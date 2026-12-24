#include<stdio.h>

void Init(double c_w[], double w[], double c[], int n)
{
    for(int i = 0; i < n; i++)
    {
        c_w[i] = c[i]/w[i];
    }
}

void sort(double c_w[], double w[], double c[], int n)
{
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n-i-1; j++)
        {
            if(c_w[j] < c_w[j+1])
            {
                double temp = c_w[j];
                c_w[j] = c_w[j+1];
                c_w[j+1] = temp;

                temp = c[j];
                c[j] = c[j+1];
                c[j+1] = temp;

                temp = w[j];
                w[j] = w[j+1];
                w[j+1] = temp;
            }
        }
    }
}

void greedy(double c_w[], double w[], double c[], int n, double W)
{
    if(n == 0)
    {
        printf("Khong co do vat nao de chon\n");
        return;
    }
    int i = 0;
    double value = 0;
    while(W >= w[i] && i <= n)
    {
        value = value + c[i];
        W = W - w[i];
        i++;
    }

    if(W < w[i])
    {
        double temp = W/w[i];
        value = value + c[i]*temp;
    }

    printf("%f", value);
}

int main()
{
    printf("Bai toan cai tui\n");
    /*
        1 chiếc túi có sức chứa tối đa W
        n đồ vậy, đồ vật thứ i có trọng lượng w[i] và giá trị c[i]
        Chọn các đồ vật sao cho giá trị của chiếc túi là lớn nhất
        Sử dụng giải thuật tham lam
        Lưu ý đây là chiếc túi phân số tức:
        nếu túi còn sức chứa 5:
        đồ vật 10kg giá trị 100 thì chiếc túi sẽ lấy 1 nửa gía trị là 50
    */

    // data
    int n = 5;
    double W =50;
    double w[] = {10, 15, 30, 20, 25};
    double c[] = {90, 100, 120, 30, 70};
    double c_w[n];
    Init(c_w, w, c, n);
    sort(c_w, w, c, n);
    printf("\n");
    greedy(c_w, w, c, n, W);
}