#include <vector>

class Cashier {
    int n;
    int cnt;
    double mult;
    int price[201];

public:
    Cashier(int n, int discount, std::vector<int>& products, std::vector<int>& prices)
        : n(n), cnt(0), mult((100 - discount) / 100.0) {
        int m = products.size();
        for (int i = 0; i < m; ++i) {
            price[products[i]] = prices[i];
        }
    }
    
    double getBill(std::vector<int> product, std::vector<int> amount) {
        long long total = 0;
        int m = product.size();
        for (int i = 0; i < m; ++i) {
            total += (long long)price[product[i]] * amount[i];
        }
        if (++cnt == n) {
            cnt = 0;
            return total * mult;
        }
        return static_cast<double>(total);
    }
};