import std;
using namespace std;

vector<string> get_input_vector(const string path) {
    vector<string> input;
    string line;
    ifstream myfile(path);
    if (myfile.is_open())
    {
        int i = 0;
        while (getline(myfile, line))
        {
            input.push_back(line);
            i++;
        }
        myfile.close();
    }
    else cout << "Unable to open file";
    return input;
}

bool is_a_tree(char c) {
    return c == '#';
}

bool is_a_tree(vector<string>& map, pair<int, int> location) {
    return map[location.first][location.second] == '#';
}

void day_3_1(vector<string> input) {
    int total_squares = 0;
    for (size_t row = 0; row < input.size(); row++) {
        int next_c1 = -1;
        size_t cur_c1 = 0;
        size_t cur_c2 = cur_c1 + 1;
        string row_str = input[row];
        while (cur_c1 + 1 < row_str.length()) {
            if (!is_a_tree(row_str[cur_c1])) {
                // top-left corner is not a tree. Keep looking for a candidate.
                cur_c1++;
                cur_c2 = cur_c1 + 1;
                continue;
            }
            else if (cur_c2 < row_str.length()) {
                // top-left corner tree found!
                if (!is_a_tree(row_str[cur_c2])) {
                    // top-right corner is not a tree. Keep looking for a candidate
                    cur_c2++;
                    continue;
                }
                else {
                    // top-right corner tree found! Only need bottom-left and bottom-right for square
                    if (next_c1 == -1) { next_c1 = int(cur_c2); }
                    size_t distance = cur_c2 - cur_c1;
                    if (row + distance >= input.size()) {
                        cur_c2++;
                        continue;
                    }
                    size_t cur_r2 = row + distance;
                    // square of trees found! Look for more trees starting from top-left tree
                    if (is_a_tree(input[cur_r2][cur_c1]) && is_a_tree(input[cur_r2][cur_c2])) {
                        total_squares++;
                        cur_c2++;
                        println("Found square {}", total_squares);
                        continue;
                    }
                    else {
                        cur_c2++;
                    }
                }
            }
            else {
                // top-right tree was unviable, resetting from closest potential candidate
                cur_c1 = (next_c1 != -1) ? next_c1 : cur_c1 + 1;
                cur_c2 = cur_c1 + 1;
                next_c1 = -1;
            }
        }
    }
    println("total squares: {}", total_squares);
}

bool is_in_bounds(vector<string>& map, int row, int col) {
    int width = map[0].length();
    int height = map.size();
    return !(col < 0 || col >= width || row < 0 || row >= height);
}

void set_location(vector<string>& map, pair<int, int>& location_src, pair<int, int>& location_dest) {
    if (is_in_bounds(map, location_dest.first, location_dest.second)) {
        location_src = { location_dest.first, location_dest.second };
    }
}

void advance_location(vector<string>& map, pair<int, int>& location) {
    if (location.second < map[location.first].length() - 1) {
        location.second++;
    }
    else if (location.first < map.size() - 1) {
        location.first++;
        location.second = 0;
    }
}

void continue_search(pair<int, int>& l2_prev, vector<string>& map, pair<int, int>& l2) {
    l2_prev = l2;
    advance_location(map, l2);
}

void day_3_2(vector<string> input) {
    set<set<pair<int, int>>> found_squares;
    list<pair<int, int>> found_trees;
    pair<int, int> l1 = { 0, 0 };
    pair<int, int> l2 = { 0 ,l1.second + 1 };
    pair<int, int> l2_prev = { -1,-1 };
    while (l1.first < input.size() - 1) {
        if (!is_a_tree(input, l1)) {
            advance_location(input, l1);
            set_location(input, l2, l1);
            advance_location(input, l2);
            continue;
        }
        else if (l2_prev != l2) {
            if (!is_a_tree(input, l2)) {
                l2_prev = l2;
                advance_location(input, l2);
                continue;
            }
            else {
                if (count(found_trees.begin(), found_trees.end(), l2) == 0) { found_trees.push_back(l2); }
                int delta_row = l2.first - l1.first;
                int delta_col = l2.second - l1.second;
                auto is_tree_in_bounds{ [](vector<string> map, pair<int,int> location) {
                    return is_in_bounds(map,location.first,location.second) && is_a_tree(map,location);
                } };
                pair<int, int> l3 = { l2.first + delta_col,l2.second - delta_row };
                pair<int, int> l4 = { l3.first - delta_row,l3.second - delta_col };
                if (is_tree_in_bounds(input, l3) && is_tree_in_bounds(input, l4)) {
                    println("Found square {} at ({}),({}),({}),({})", found_squares.size(), l1, l2, l3, l4);
                    found_squares.insert({ l1, l2, l3, l4 });
                    continue_search(l2_prev, input, l2);
                    continue;
                }
                else {
                    continue_search(l2_prev, input, l2);
                    continue;
                }
            }
        }
        else {
            if (!found_trees.empty()) {
                set_location(input, l1, found_trees.front());
                found_trees.pop_front();
                if (!found_trees.empty()) {
                    set_location(input, l2, found_trees.front());
                }
                else {
                    break;
                }
            }
            else {
                advance_location(input, l1);
                set_location(input, l1, l2);
                advance_location(input, l2);
            }
            continue_search(l2_prev, input, l2);
        }
    }
    println("total rotated squares {}", found_squares.size());
}

int main() {
    auto input = get_input_vector("input3.txt");
    day_3_1(input);
    day_3_2(input);
}
