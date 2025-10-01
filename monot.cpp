#include <fstream>
#include <string>
#include <vector>

int charToVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'E') return 10 + (c - 'A');
    return -1; 
}

long long ipow(int base, int exp) {
    long long result = 1;
    for (int i = 0; i < exp; ++i)
        result *= base;
    return result;
}

bool is_monotone(const std::string& func, int k, int n) {
    long long L = func.size();

    std::vector<long long> step(n);
    step[n-1] = 1;
    for (int i = n-2; i >= 0; --i)
        step[i] = step[i+1] * k;

    for (int d = 0; d < k-1; ++d) {
        long long idx1 = 0, idx2 = 0;
        for (int j = 0; j < n; ++j) {
            idx1 = idx1 * k + d;
            idx2 = idx2 * k + (d + 1);
        }
        int f1 = charToVal(func[idx1]);
        int f2 = charToVal(func[idx2]);
        if (f1 < 0 || f2 < 0 || f1 > f2)
            return false;
    }

    for (long long idx = 0; idx < L; ++idx) {
        int f1 = charToVal(func[idx]);
        if (f1 < 0) return false;

        for (int j = 0; j < n; ++j) {
            int xj = (idx / step[j]) % k;
            if (xj < k-1) {
                long long idx2 = idx + step[j];
                int f2 = charToVal(func[idx2]);
                if (f2 < 0 || f1 > f2)
                    return false;
            }
        }
    }

    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 3) return 1;

    std::ifstream fin(argv[1]);
    std::ofstream fout(argv[2]);
    if (!fin.is_open() || !fout.is_open()) return 1;

    int k, n;
    fin >> k >> n;
    if (k < 2 || k > 15 || n <= 0 || n > 15) {
        fout << 0;
        return 0;
    }

    long long m = ipow(k, n);

    std::string func;
    fin >> func;
    if ((long long)func.size() != m) {
        fout << 0;
        return 0;
    }

    fout << (is_monotone(func, k, n) ? 1 : 0);
    return 0;
}
