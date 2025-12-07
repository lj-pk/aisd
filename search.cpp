#include <iostream>
#include <iomanip>

int linearSearch1(const int* S, int n, int x)
{
    unsigned op_count = 0;
    if (!S) return -1;
    int pos = -1;

    for (int i = 0; i < n; i++) {
        op_count++;
        if (S[i] == x) {
            pos = i;
            break;
        }
    }

    std::cout << "op_count: " << std::setw(6) << op_count << "\t| ";

    return pos;
}

int binarySearch1(const int* S, int n, int x)
{
    unsigned op_count = 0;
    if (!S) return -1;
    int pos = -1;
    int left_i = 0, right_i = n-1;

    while (left_i <= right_i) {
        op_count++;
        int mid = (left_i + right_i) / 2;
        if (S[mid] == x) {
            pos = mid;
            break;
        } else if (S[mid] > x) {
            right_i = mid - 1;
        } else {
            left_i = mid + 1;
        }
    }

    std::cout << "op_count: " << std::setw(6) << op_count << "\t| ";

    return pos;
}

void testSearch(int (*search)(const int*, int, int), const int* data, int len, int to_find) {
    const int found_at = search(data, len, to_find);
    if (found_at == -1) {
        std::cout << to_find << " not found" << std::endl;
    } else {
        std::cout << to_find << " found at: " << found_at << " with value: " << data[found_at] << std::endl;
    }
}

int main() {
    constexpr int len_1 = 1000;
    int* s_1 = new int [len_1];

    for (int i = 0; i < len_1; i++) {
        s_1[i] = i + 1;
    }

    std::cout << "Linear search test" << std::endl;
    testSearch(linearSearch1, s_1, len_1, 4);
    testSearch(linearSearch1, s_1, len_1, -4);
    testSearch(linearSearch1, s_1, len_1, 5);
    testSearch(linearSearch1, s_1, len_1, 15);
    testSearch(linearSearch1, s_1, len_1, 0);
    testSearch(linearSearch1, s_1, len_1, 1);
    testSearch(linearSearch1, s_1, len_1, 10);
    testSearch(linearSearch1, s_1, len_1, 100);
    std::cout << std::endl;

    std::cout << "Binary search test" << std::endl;
    for (int i = 0; i < 20; i++) {
        testSearch(binarySearch1, s_1, len_1, -5+i);
    }
    testSearch(binarySearch1, s_1, len_1, 1);
    testSearch(binarySearch1, s_1, len_1, 100);

    delete[] s_1;
    return 0;
}


//sortowanie interpolacyjne i porównanie z binary