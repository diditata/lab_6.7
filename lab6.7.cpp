#include <iostream>
#include <ctime>
#include "Array.h"
#include "Algorithms.h"

using namespace std;

int main()
{
    int n;

    cout << "n = ";
    cin >> n;

    Array a(n);

    srand((unsigned)time(NULL));

    for (int i = 0; i < n; i++)
    {
        a[i] = -50 + rand() % 101;
    }

    cout << "Array:\n";
    cout << a;

    Array::iterator min = ::min_element(a.begin(), a.end());

    if (min != a.end())
    {
        cout << "\nMinimum element: "
            << *min << endl;
    }

    Predicate<Array::value_type>* pos =
        new Positive<Array::value_type>();

    Array::iterator minPositive =
        ::min_element_if(a.begin(), a.end(), *pos);

    if (minPositive != a.end())
    {
        cout << "Minimum positive element: "
            << *minPositive << endl;
    }
    else
    {
        cout << "No positive elements" << endl;
    }

    Predicate<Array::value_type>* neg =
        new Negative<Array::value_type>();

    Array::iterator minNegative =
        ::min_element_if(a.begin(), a.end(), *neg);

    if (minNegative != a.end())
    {
        cout << "Minimum negative element: "
            << *minNegative << endl;
    }
    else
    {
        cout << "No negative elements" << endl;
    }

    delete pos;
    delete neg;

    return 0;
}