import std;
using namespace std;

vector<int> get_input_vector(string path) {
    vector<int> input;
    string line;
    ifstream myfile(path);
    if (myfile.is_open())
    {
        int i = 0;
        while (getline(myfile, line))
        {
            input.push_back(stoi(line));
            i++;
        }
        myfile.close();
    }
    else cout << "Unable to open file";
    return input;
}

vector<int> comparison_to_n_keys(function<bool(int,int)>& comparison, vector<int> counter_keys, unordered_map<int, int> counter,
                                 size_t top_n, vector<pair<int, int>>& top) {
    for (size_t i = 0; i < counter_keys.size(); i++) {
        int key = counter_keys.at(i),
            value = counter.at(key);
        pair<int, int> p{ key, value };
        if (top.size() == 0) {
            top.push_back(p);
        }
        else {
            size_t position = 0;
            while (position < top_n && position < top.size()) {
                int old_value = top.at(position).second;
                if (comparison(value,old_value)) {
                    top.insert(top.begin() + position, p);
                    break;
                }
                position++;
            }
        }
    }
    top.resize(top_n);
    vector<int> keys(top_n);
    for (size_t k = 0; k < top_n; k++) {
        keys[k] = top.at(k).first;
    }
    return keys;
}

int main()
{
    vector<int> input = get_input_vector("input1.txt");
    unordered_map<int, int> counter;
    vector<int> counter_keys;
    for (size_t i = 0; i < input.size(); i++) {
        int cur = input.at(i);
        if (!counter.contains(cur)) {
            counter[cur] = 1;
            counter_keys.push_back(cur);
        }
        else {
            counter[cur]++;
        }
    }

    size_t top_n = 3;
    vector<pair<int,int>> top;

    function<bool(int, int)> a_geq_b = [](int a, int b) {
        return a >= b;
        };
    auto keys = comparison_to_n_keys(a_geq_b, counter_keys, counter, top_n, top);
    println("top 3:{} and their keys: {}",top,keys);
    int result = accumulate(keys.begin(), keys.end(), 1, multiplies<int>());
    println("result: {}", result);

    function<bool(int, int)> a_leq_b = [](int a, int b) {
        return a <= b;
        };
    keys = comparison_to_n_keys(a_leq_b, counter_keys, counter, top_n, top);
    println("top 3:{} and their keys: {}", top, keys);
    result = accumulate(keys.begin(), keys.end(), 1, multiplies<int>());
    println("result: {}", result);

    return 0;
}