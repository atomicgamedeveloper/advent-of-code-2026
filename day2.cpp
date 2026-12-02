import std;
using namespace std;

string get_instructions(string path) {
    string line;
    string input;
    ifstream myfile(path);
    if (myfile.is_open())
    {
        getline(myfile, line);
        myfile.close();
    }
    else cout << "Unable to open file";
    return line;
}

static void day_2_1(string& input, unordered_map<char, pair<size_t, vector<int>>>& steps) {
    // Count steps to every instruction
    char cur_pos = 'r';
    int sum = 0;
    for (size_t instr = 0; instr < input.length(); instr++) {
        char dest_letter = input[instr];
        int dest_pos_in_rainbow = steps[dest_letter].first;
        sum += steps[cur_pos].second[dest_pos_in_rainbow];
        cur_pos = dest_letter;
    }
    print("Result: {}", sum);
}

static void day_2_2(string& input, unordered_map<char, pair<size_t, vector<int>>>& steps, string& rainbow_str) {
    // Put count number of each letter in input in map
    unordered_map<char, int> instr_counter;
    for (size_t i = 0; i < input.length(); i++) {
        char cur_letter = input[i];
        if (!instr_counter.contains(cur_letter)) {
            instr_counter[cur_letter] = 1;
        }
        else {
            instr_counter[cur_letter]++;
        }
    }

    // Count steps to every instruction
    char cur_pos = 'r';
    int sum = 0;
    size_t instr = 0;
    size_t char_idx = steps[cur_pos].first;
    while (instr < input.length()) {
        char char_idx_letter = rainbow_str[char_idx];
        // Take a step
        if (instr_counter[char_idx_letter] > 0) {
            sum += steps[cur_pos].second[char_idx];
            instr_counter[char_idx_letter]--;
            instr++;

            // We are now focusing on a new colour, meaning new offsets
            if (cur_pos != rainbow_str[char_idx]) {
                cur_pos = rainbow_str[char_idx];
            }
        }
        else {
            char_idx--;
            if (char_idx == -1) { char_idx = rainbow_str.length() - 1; }
        }
    }
    print("Result: {}", sum);
}

int main()
{
    // Make offset vector for each destination from each starting letter
    // Also save the character's position in the rainbow string
    string rainbow_str = "roygbv";
    unordered_map<char,pair<size_t,vector<int>>> steps;
    for (size_t i = 0; i < rainbow_str.length(); i++) {
        vector<int> offset(rainbow_str.length());
        iota(offset.begin(), offset.end(), 1);
        rotate(offset.begin(), offset.end() - (i+1), offset.end());
        steps[rainbow_str[i]] = { i, offset };
    }

    string input = get_instructions("input2.txt");

    println("2.1\n");
    day_2_1(input, steps);

    println("\n2.2\n");
    day_2_2(input, steps,rainbow_str);

    return 0;
}