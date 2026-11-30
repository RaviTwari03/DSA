class Cashier {
    int n;
    int discount;
    long long count = 0;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        priceMap.reserve(products.size());
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        ++count;
        long long total = 0;
        for (size_t i = 0; i < product.size(); ++i) {
            total += 1LL * priceMap[product[i]] * amount[i];
        }
        if (count % n == 0) {
            return total * (100.0 - discount) / 100.0;
        }
        return static_cast<double>(total);
    }
};



/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */