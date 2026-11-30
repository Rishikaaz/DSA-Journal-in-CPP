class Cashier {
private:
    int n;
    int discount;
    int customerCount;
    int priceMap[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discount(discount), customerCount(0), priceMap{} {
        for (size_t i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        long long subtotal = 0;

        for (size_t j = 0; j < product.size(); j++) {
            subtotal += static_cast<long long>(amount[j]) * priceMap[product[j]];
        }

        double total = static_cast<double>(subtotal);
        if (customerCount % n == 0) {
            total = total * (100.0 - discount) / 100.0;
        }
        return total;
    }
};
/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */