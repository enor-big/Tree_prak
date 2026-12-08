#include "bridge.cpp"
#include <numeric>
#include <string>

constexpr int limit = 10000;

void printTree(State& state, const std::string& status) {
    auto tree = state.snapshot();
    std::cout << "{\"status\":\"" << status << "\",\"count\":" << state.keys.size()
              << ",\"mode\":" << state.mode << ",\"nodes\":[";
    bool first = true;
    for (std::size_t i = 0; i < tree.size();) {
        auto count = tree[i + 5];
        if (!first) std::cout << ',';
        first = false;
        std::cout << '[' << tree[i] << ',' << tree[i + 1] << ',' << tree[i + 2]
                  << ',' << tree[i + 3] << ',' << tree[i + 4];
        for (int j = 0; j < count; ++j) std::cout << ',' << tree[i + 6 + j];
        std::cout << ']';
        i += 6 + count;
    }
    std::cout << "]}" << std::endl;
}

int main() {
    auto state = std::make_unique<State>(0, 2);
    std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> draw(-999999, 999999);
    std::vector<int> order;
    for (int key : {42, 24, 68, 12, 32, 54, 81, 6, 18, 28, 37, 49, 61, 75, 92}) {
        ts_add(state.get(), key);
        order.push_back(key);
    }
    std::string action;
    int value;

    while (std::cin >> action >> value) {
        std::string status = "ok";
        if (action == "add") {
            if (state->keys.count(value)) status = "duplicate";
            else if (state->keys.size() >= limit) status = "limit";
            else if (ts_add(state.get(), value) == 1) order.push_back(value);
            else status = "error";
        } else if (action == "remove") {
            int result = ts_remove(state.get(), value);
            if (result == 1) order.erase(std::find(order.begin(), order.end(), value));
            else status = result == 0 ? "missing" : "error";
        } else if (action == "clear") {
            state = std::make_unique<State>(state->mode, 2);
            order.clear();
        } else if (action == "random") {
            if (value < 1 || value > limit - static_cast<int>(state->keys.size())) {
                status = "limit";
            } else {
                for (int k = 0; k < value; ++k) {
                    int key;
                    do { key = draw(generator); } while (state->keys.count(key));
                    if (ts_add(state.get(), key) != 1) {
                        status = "error";
                        break;
                    }
                    order.push_back(key);
                }
            }
        } else if (action == "mode" && value >= 0 && value <= 4 && value != state->mode) {
            auto next = std::make_unique<State>(value, 2);
            for (int key : order) {
                if (ts_add(next.get(), key) != 1) {
                    status = "error";
                    break;
                }
            }
            if (status == "ok") state = std::move(next);
        }
        printTree(*state, status);
    }
}
