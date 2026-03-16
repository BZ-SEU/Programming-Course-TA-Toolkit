#include <iostream>
using namespace std;
const double filter[4] = {-2.5, 0, 1, 1.5};
double upkernel[4] = {-1, 0, 1, 0};
double udkenel[4] = {-1, 1, -1, 1};
void conv(double *w, double *result, int step)
{
    for (int i = 0; i < 17; i += step)
    {
        result[i / step] = 0;
        for (int j = 0; j < 4; ++j)
        {
            result[i / step] += w[i + j] * filter[j];
        }
    }
}
void conv2(double *w, double *result, int step, double *kernel)
{
    for (int i = 0; i < 24; i += step)
    {
        result[i / step] = 0;
        for (int j = 0; j < 4; ++j)
        {
            result[i / step] += w[i + j] * kernel[j];
        }
    }
}

int main()
{

    double *w = new double[20];
    double ww[27] = {
        1, 1, 12, 14, 12,
        10, 6, 20, 7, 5,
        3, 2, 1, 1, 10,
        14, 13, 12, 12, 12,
        9, 7, 17, 1, 1,
        1, 0};
    double *result = new double[10];
    double *res2 = new double[27];
    double *res3 = new double[27];
    for (int i = 0; i < 20; ++i)
    {
        w[i] = rand() % 20 + 1;
    }
    conv(w, result, 2);
    conv2(ww, res2, 1, upkernel);
    conv2(ww, res3, 1, udkenel);
    cout << "卷积核\n";
    for (int i = 0; i < 4; ++i)
    {
        cout << filter[i] << " ";
    }
    cout << "\n特征信号\n";
    for (int i = 0; i < 20; ++i)
    {
        cout << w[i] << " ";
        if (i % 10 == 9)
            cout << endl;
    }
    cout << "卷积后的特征值：\n";
    for (int i = 0; i < 9; ++i)
    {
        cout << result[i] << " ";
    }
    cout << endl;
    delete[] w;
    delete[] result;
    cout << "  ------------------------\n";
    for (int i = 0; i < 24; ++i)
    {
        if (res2[i] > 12)
        {
            cout << "在" << i << "位置检测到【上升】信号 " << endl;
        }
    }
    for (int i = 2; i < 24; ++i)
    {
        if (abs(res3[i]) > 10)
            cout << "在" << i << "位置检测到【毛刺】信号 " << endl;
    }
    delete[] res2;
    delete[] res3;
    return 0;
}