#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <utility>
#include <algorithm>
#include <random>
#include <string>
using namespace std;

void uniform_vector(vector<int>& arr, double min_val = 0, double max_val = 1000000)
{
    int n = (int)arr.size();
    if (n == 0) return;
    if (n == 1) { arr[0] = (int)llround(min_val); return; }

    long double step = (max_val - min_val) / (n - 1);
    for (int i = 0; i < n; ++i)
        arr[i] = (int)llround(min_val + step * i);
}

void exp_vector(vector<int>& arr, double min_pow = 1, double max_pow = 6, double base = 10)
{
    int n = (int)arr.size();
    if (n == 0) return;
    if (n == 1) { arr[0] = (int)llround(pow(base, min_pow)); return; }

    long double step = (max_pow - min_pow) / (n - 1);
    for (int i = 0; i < n; ++i) {
        long double exponent = min_pow + step * i;
        arr[i] = (int)llround(pow(base, (double)exponent));
    }
}
void random_uniform_vector(vector<int>& arr, int min_val, int max_val, mt19937& gen)
{
    uniform_int_distribution<int> dist(min_val, max_val);
    for (int i = 0; i < (int)arr.size(); ++i)
        arr[i] = dist(gen);
    sort(arr.begin(), arr.end());
}

void random_exp_vector(vector<int>& arr, mt19937& gen)
{

    uniform_real_distribution<double> exp_dist(1.0, 6.0);
    for (int i = 0; i < (int)arr.size(); ++i) {
        double e = exp_dist(gen);
        arr[i] = (int)llround(pow(10.0, e));
    }
    sort(arr.begin(), arr.end());
}
pair<int, long> binary_search(const vector<int>& arr, int key)
{
    long op_counter = 0;
    int left = 0;
    int right = (int)arr.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        ++op_counter;
        if (arr[mid] == key) return { mid, op_counter };

        ++op_counter;
        if (arr[mid] < key) left = mid + 1;
        else right = mid - 1;
    }
    return { -1, op_counter };
}

pair<int, long> interpolation_search(const vector<int>& arr, int key)
{
    long op_counter = 0;
    int left = 0;
    int right = (int)arr.size() - 1;

    while (left <= right) {
        ++op_counter;
        if (key < arr[left]) break;

        ++op_counter;
        if (key > arr[right]) break;

        if (arr[left] == arr[right]) {
            ++op_counter;
            if (arr[left] == key) return { left, op_counter };
            break;
        }

        long long numerator = (long long)(key - arr[left]) * (right - left);
        int pos = left + (int)(numerator / (arr[right] - arr[left]));

        if (pos < left) pos = left;
        if (pos > right) pos = right;

        ++op_counter;
        if (arr[pos] == key) return { pos, op_counter };

        ++op_counter;
        if (arr[pos] < key) left = pos + 1;
        else right = pos - 1;
    }
    return { -1, op_counter };
}
bool is_present(const vector<int>& arr, int x)
{
    int left = 0, right = (int)arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == x) return true;
        if (arr[mid] < x) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}

int make_missing_key(const vector<int>& arr, mt19937& gen)
{
    uniform_int_distribution<int> dist(arr.front() - 1000, arr.back() + 1000);

    int x = dist(gen);         
    int attempts = 1;           

    while (is_present(arr, x) && attempts <= 10000) {
        x = dist(gen);          
        ++attempts;             
    }

    if (!is_present(arr, x)) return x; 
    for (int i = 0; i + 1 < (int)arr.size(); ++i) {
        if (arr[i + 1] - arr[i] > 1) return arr[i] + 1;
    }

    return arr.back() + 1;
} 

int make_worst_missing_key_exp(const vector<int>& arr, mt19937& gen)
{
    int lo = (int)arr.size() / 10;
    int hi = (int)arr.size() / 2;
    if (lo < 0) lo = 0;
    if (hi <= lo) hi = (int)arr.size() - 1;

    int low_val = arr[lo];
    int high_val = arr[hi];

    uniform_int_distribution<int> dist(low_val, high_val);

    int x = dist(gen);          
    int attempts = 1;

    while (is_present(arr, x) && attempts <= 10000) {
        x = dist(gen);
        ++attempts;
    }

    if (!is_present(arr, x)) return x;

    for (int i = 0; i + 1 < (int)arr.size(); ++i) {
        if (arr[i + 1] - arr[i] > 1) return arr[i] + 1;
    }

    return arr.back() + 1;
}

string toComma(double v)
{
    string s = to_string(v);
    replace(s.begin(), s.end(), '.', ',');
    return s;
}

void write_row(ofstream& file, int size, const string& test_case,
    double binary_ops, double interp_ops)
{
    file << size << ";"
        << test_case << ";"
        << toComma(binary_ops) << ";"
        << toComma(interp_ops) << "\n";
}
int main()
{
    ofstream file("kursovay.csv");
    file << "size;case;binary_ops;interp_ops\n";

    random_device rd;
    mt19937 gen(rd());

    const int NUM_DATASETS = 500; 

    vector<int> sizes = { 100, 500, 1000, 2000, 5000, 10000, 20000, 30000 };

    for (int size : sizes) {
        double sum_ubp = 0, sum_uip = 0; 
        double sum_ubm = 0, sum_uim = 0; 
        double sum_ebp = 0, sum_eip = 0; 
        double sum_ebm = 0, sum_eim = 0; 

        for (int t = 0; t < NUM_DATASETS; ++t) {
            vector<int> lin_arr(size);
            random_uniform_vector(lin_arr, 0, 1000000, gen);

            uniform_int_distribution<int> idx_dist(0, size - 1);

            int key_present = lin_arr[idx_dist(gen)];
            int key_missing = make_missing_key(lin_arr, gen);

            sum_ubp += binary_search(lin_arr, key_present).second;
            sum_uip += interpolation_search(lin_arr, key_present).second;

            sum_ubm += binary_search(lin_arr, key_missing).second;
            sum_uim += interpolation_search(lin_arr, key_missing).second;

            vector<int> exp_arr(size);
            random_exp_vector(exp_arr, gen);

            int key_present_e = exp_arr[idx_dist(gen)];
            int key_missing_e = make_worst_missing_key_exp(exp_arr, gen);

            sum_ebp += binary_search(exp_arr, key_present_e).second;
            sum_eip += interpolation_search(exp_arr, key_present_e).second;

            sum_ebm += binary_search(exp_arr, key_missing_e).second;
            sum_eim += interpolation_search(exp_arr, key_missing_e).second;
        }

        write_row(file, size, "uniform_present",
            sum_ubp / NUM_DATASETS, sum_uip / NUM_DATASETS);
        write_row(file, size, "uniform_missing",
            sum_ubm / NUM_DATASETS, sum_uim / NUM_DATASETS);
        write_row(file, size, "exp_present",
            sum_ebp / NUM_DATASETS, sum_eip / NUM_DATASETS);
        write_row(file, size, "exp_missing",
            sum_ebm / NUM_DATASETS, sum_eim / NUM_DATASETS);
    }

    file.close();
    return 0;
}
