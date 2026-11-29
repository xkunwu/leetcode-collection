class ProductOfNumbers {
    /** 1352. Product of the Last K Numbers
     * https://leetcode.com/problems/product-of-the-last-k-numbers/
     */
    vector<int> products;
    int zdis;
public:
    ProductOfNumbers() : zdis(0) {
        products.push_back(1);
    }
    
    void add(int num) {
        if (0 == num) {
            zdis = 0;
            products.push_back(1);
        } else {
            ++zdis;
            products.push_back(num * products.back());
        }
    }
    
    int getProduct(int k) {
        if (k > zdis) return 0;
        return products.back() / products[products.size() - 1 - k];
    }
};

/**
 * Your ProductOfNumbers object will be instantiated and called as such:
 * ProductOfNumbers* obj = new ProductOfNumbers();
 * obj->add(num);
 * int param_2 = obj->getProduct(k);
 */

class ProductOfNumbers {
    vector<int> products;
public:
    ProductOfNumbers() {
        products.push_back(1);
    }
    
    void add(int num) {
        if (0 == num) {
            products.clear();
            products.push_back(1);
        } else {
            products.push_back(num * products.back());
        }
    }
    
    int getProduct(int k) {
        const int bi = products.size() - 1;
        if (k > bi) return 0;
        return products.back() / products[bi - k];
    }
};

class ProductOfNumbers {
    vector<int> products;
    int zdis;
public:
    ProductOfNumbers() {
        zdis = 0;
        products.reserve(40001);
        products[0] = 1;
    }
    
    void add(int num) {
        if (0 == num) {
            zdis = 0;
        } else {
            products[++zdis] = num;
            products[zdis] *= products[zdis - 1];
        }
    }
    
    int getProduct(int k) {
        if (k > zdis) return 0;
        return products[zdis] / products[zdis - k];
    }
};