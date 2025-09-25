#include <fstream>
#include <bitset>
#include <string>

bool isLinear(const std::bitset<(1<<15)>& f, int n, int m) {
    std::bitset<(1<<15)> coeff = f;

    for (int i = 0; i < n; i++) {
        for (int mask = 0; mask < m; mask++) {
            if (mask & (1ULL << i))
                coeff[mask] = coeff[mask] ^ coeff[mask ^ (1ULL << i)];
        }
    }

    for (int mask = 0; mask < m; mask++) {
        if (__builtin_popcount(mask) > 1 && coeff[mask])
            return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 3) return 1;

    std::ifstream fin(argv[1]);
    std::ofstream fout(argv[2]);
    if (!fin.is_open() || !fout.is_open()) return 1;

    int n, d;
    fin >> d >> n;
    if (n < 0 || n > 15) {
        fout << 0;
        return 0;
    }

    int m = 1 << n;
    int half = m >> 1;

    std::string func;
    func.reserve(m);
    fin >> func; 
    std::bitset<(1<<15)> f; 

    for (int i = 0; i < m; ++i) {
        f[i] = (func[i] == '1');
    }

    bool preserves0 = (f[0] == 0);
    bool preserves1 = (f[m - 1] == 1);
    bool selfdual = true;

    for (int i = 0; i < half; ++i) {
        if (f[i] != (1 - f[m - 1 - i])) {
            selfdual = false;
            break;
        }
    }

    if (preserves1 || selfdual || preserves0) {
        fout << 0;
        return 0;
    }

    bool linear = isLinear(f, n, m);

    if (!preserves0 && !preserves1 && !selfdual && !linear) {
        fout << 1; 
    } else {
        fout << 0; 
    }

    return 0;
}
