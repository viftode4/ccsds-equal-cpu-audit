// CPU-bounded soft decoding with an exact-search comparator.
#include <algorithm>
#include <array>
#include <cstdint>
#include <ctime>
#include <iostream>
#include <numeric>
#ifdef __BMI2__
#include <immintrin.h>
#endif
#include <queue>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

using Word = __uint128_t;
using Syndrome = uint64_t;
using Cost = int64_t;
constexpr Cost infinity = INT64_MAX / 4;
constexpr int max_bits = 128;
constexpr int group_size = 4;

Word bit(int i) { return Word{1} << i; }
int first(Word x) {
    uint64_t low = x;
    return low ? __builtin_ctzll(low) : 64 + __builtin_ctzll(x >> 64);
}
int count(Word x) { return __builtin_popcountll(x) + __builtin_popcountll(x >> 64); }
int parity(Word x) { return count(x) & 1; }

int64_t cpu_ns() {
    timespec stamp{};
    if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &stamp)) throw std::runtime_error("process clock");
    return stamp.tv_sec * 1000000000LL + stamp.tv_nsec;
}

Word parse_word(const std::string& hex) {
    Word x = 0;
    if (hex.empty() || hex.size() > 32) throw std::runtime_error("hex word length");
    for (char c : hex) {
        if (c >= '0' && c <= '9') x = (x << 4) | (c - '0');
        else if (c >= 'a' && c <= 'f') x = (x << 4) | (c - 'a' + 10);
        else throw std::runtime_error("hex digit");
    }
    return x;
}

struct Code {
    int n;
    Word all;
    std::vector<Word> checks;
    std::array<Syndrome, max_bits> column{};

    Code(int n_, const std::vector<Word>& rows) : n(n_), all(~Word{0} >> (128 - n_)), checks(rows) {
        for (size_t j = 0; j < checks.size(); ++j) {
            if (!checks[j] || (checks[j] & ~all)) throw std::runtime_error("invalid parity row");
            for (Word x = checks[j]; x; x &= x - 1) column[first(x)] |= Syndrome{1} << j;
        }
    }

    Syndrome syndrome(Word x) const {
        Syndrome out = 0;
        for (; x; x &= x - 1) out ^= column[first(x)];
        return out;
    }
};

struct Frame {
    std::array<Cost, max_bits> weight{};
    std::vector<int> order;
    Word hard = 0;
    Syndrome target;

    Frame(const Code& code, const std::vector<int>& llr) : order(code.n) {
        for (int i = 0; i < code.n; ++i) {
            if (llr[i] < 0) hard |= bit(i);
            weight[i] = std::abs(Cost{llr[i]});
        }
        target = code.syndrome(hard);
        std::iota(order.begin(), order.end(), 0);
        std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return weight[a] < weight[b]; });
    }

    Cost cost(Word x) const {
        Cost out = 0;
        for (; x; x &= x - 1) out += weight[first(x)];
        return out;
    }
};

struct Basis {
    std::array<Syndrome, 64> image{};
    std::array<Word, 64> preimage{};
    std::vector<int> free_bits;
    std::vector<Word> moves;

    Basis(const Code& code, const Frame& frame) {
        for (int i : frame.order) {
            Syndrome s = code.column[i];
            Word x = bit(i);
            while (s) {
                int p = 63 - __builtin_clzll(s);
                if (!image[p]) {
                    image[p] = s;
                    preimage[p] = x;
                    break;
                }
                s ^= image[p];
                x ^= preimage[p];
            }
            if (!s) {
                free_bits.push_back(i);
                moves.push_back(x);
            }
        }
    }

    Word solve(Syndrome s) const {
        Word x = 0;
        while (s) {
            int p = 63 - __builtin_clzll(s);
            if (!image[p]) throw std::runtime_error("inconsistent syndrome");
            s ^= image[p];
            x ^= preimage[p];
        }
        return x;
    }
};

struct Answer {
    Word correction;
    Cost value;
    uint64_t work = 0;
    bool certified = false;

    void consider(Word x, Cost v) {
        if (v < value) {
            value = v;
            correction = x;
        }
    }
};

struct Guess {
    Cost partial;
    size_t last;
    Word correction;
    bool operator>(const Guess& other) const { return partial > other.partial; }
};

// Enumerate free-coordinate flips by increasing partial weight. Appending
// the next bit and replacing the last bit generate each nonempty subset once.
Answer gcd(const Frame& frame, const Basis& basis, int64_t deadline) {
    Word center = basis.solve(frame.target);
    Answer answer{center, frame.cost(center)};
    std::priority_queue<Guess, std::vector<Guess>, std::greater<Guess>> queue;
    if (!basis.free_bits.empty()) {
        queue.push({frame.weight[basis.free_bits[0]], 0, center ^ basis.moves[0]});
    }
    while (!queue.empty() && queue.top().partial < answer.value) {
        if (cpu_ns() >= deadline) return answer;
        Guess current = queue.top();
        queue.pop();
        ++answer.work;
        answer.consider(current.correction, frame.cost(current.correction));
        size_t next = current.last + 1;
        if (next == basis.free_bits.size()) continue;
        Cost added = current.partial + frame.weight[basis.free_bits[next]];
        Word extended = current.correction ^ basis.moves[next];
        Cost shifted = added - frame.weight[basis.free_bits[current.last]];
        if (shifted < answer.value) queue.push({shifted, next, extended ^ basis.moves[current.last]});
        if (added < answer.value) queue.push({added, next, extended});
    }
    answer.certified = true;
    return answer;
}

struct Group {
    Syndrome mask;
    std::vector<std::pair<int, unsigned>> columns;
};

struct Geometry {
    std::vector<Group> groups;
    std::array<int, max_bits> incidences{};

    explicit Geometry(const Code& code) {
        const int rows = code.checks.size();
        Syndrome pending = ~Syndrome{0} >> (64 - rows);
        while (pending) {
            Group group{};
            Word support = 0;
            for (int j = 0; j < group_size && pending; ++j) {
                int selected = __builtin_ctzll(pending);
                int overlap = -1;
                for (Syndrome left = pending; left; left &= left - 1) {
                    int i = __builtin_ctzll(left);
                    int shared = count(support & code.checks[i]);
                    if (shared > overlap) {
                        overlap = shared;
                        selected = i;
                    }
                }
                Syndrome chosen = Syndrome{1} << selected;
                pending ^= chosen;
                group.mask |= chosen;
                support |= code.checks[selected];
            }
            for (Word x = support; x; x &= x - 1) {
                int i = first(x);
                unsigned pattern = project(code.column[i], group.mask);
                group.columns.emplace_back(i, pattern);
                ++incidences[i];
            }
            groups.push_back(std::move(group));
        }
    }

    static unsigned project(Syndrome s, Syndrome mask) {
#ifdef __BMI2__
        return _pext_u64(s, mask);
#else
        unsigned projection = 0;
        unsigned out_bit = 1;
        for (; mask; mask &= mask - 1, out_bit <<= 1) {
            if (s & (mask & -mask)) projection |= out_bit;
        }
        return projection;
#endif
    }
};

using Table = std::array<Cost, 1 << group_size>;

// Suffix j permits every pivot column and free columns j onward. For each
// group, exact syndrome costs consider just that group's own check equations.
// A column's integer weight is divided among the groups it touches.
class SuffixBounds {
    const Geometry& geometry;
    std::vector<std::vector<Table>> tables;

public:
    SuffixBounds(const Code& code, const Geometry& geometry_, const Frame& frame, const Basis& basis)
        : geometry(geometry_), tables(geometry.groups.size()) {
        std::array<int, max_bits> free_index;
        free_index.fill(-1);
        for (size_t j = 0; j < basis.free_bits.size(); ++j) free_index[basis.free_bits[j]] = j;
        std::array<int, max_bits> charged{};
        for (size_t g = 0; g < geometry.groups.size(); ++g) {
            const Group& group = geometry.groups[g];
            unsigned states = 1U << __builtin_popcountll(group.mask);
            auto& layers = tables[g];
            layers.resize(basis.free_bits.size() + 1);
            std::array<Cost, max_bits> shares{};
            for (auto [i, pattern] : group.columns) {
                shares[i] = frame.weight[i] / geometry.incidences[i];
                if (charged[i]++ < frame.weight[i] % geometry.incidences[i]) ++shares[i];
            }
            auto update = [states](const Table& from, Table& to, unsigned pattern, Cost weight) {
                for (unsigned s = 0; s < states; ++s) to[s] = std::min(from[s], from[s ^ pattern] + weight);
            };
            Table pivots, next;
            pivots.fill(infinity);
            pivots[0] = 0;
            for (auto [i, pattern] : group.columns) {
                if (free_index[i] == -1) {
                    update(pivots, next, pattern, shares[i]);
                    std::copy_n(next.begin(), states, pivots.begin());
                }
            }
            layers.back() = pivots;
            for (size_t j = basis.free_bits.size(); j > 0; --j) {
                int i = basis.free_bits[j - 1];
                unsigned pattern = Geometry::project(code.column[i], group.mask);
                update(layers[j], layers[j - 1], pattern, shares[i]);
            }
        }
    }

    Cost operator()(size_t suffix, Syndrome residual) const {
        Cost bound = 0;
        for (size_t g = 0; g < geometry.groups.size(); ++g) {
            Cost part = tables[g][suffix][Geometry::project(residual, geometry.groups[g].mask)];
            if (part == infinity) return infinity;
            bound += part;
        }
        return bound;
    }
};

struct PrefixGuess {
    size_t next;
    Cost paid, bound;
    Syndrome residual;
    Word completed;
    bool operator>(const PrefixGuess& other) const {
        return std::tie(bound, paid) > std::tie(other.bound, other.paid);
    }
};

Answer clustered(const Code& code, const Frame& frame, const Basis& basis,
                 const Geometry& geometry, int64_t deadline) {
    Word center = basis.solve(frame.target);
    Answer answer{center, frame.cost(center)};
    for (Word move : basis.moves) answer.consider(center ^ move, frame.cost(center ^ move));
    if (!answer.value || basis.moves.empty()) {
        answer.certified = true;
        return answer;
    }
    if (cpu_ns() >= deadline) return answer;
    SuffixBounds lower(code, geometry, frame, basis);
    std::priority_queue<PrefixGuess, std::vector<PrefixGuess>, std::greater<PrefixGuess>> queue;
    queue.push({0, 0, lower(0, frame.target), frame.target, center});
    while (!queue.empty() && queue.top().bound < answer.value) {
        if (cpu_ns() >= deadline) return answer;
        PrefixGuess node = queue.top();
        queue.pop();
        ++answer.work;
        const size_t j = node.next;
        const int i = basis.free_bits[j];
        const size_t suffix = j + 1;
        Cost paid = node.paid + frame.weight[i];
        Syndrome residual = node.residual ^ code.column[i];
        Word completed = node.completed ^ basis.moves[j];
        if (paid < answer.value) answer.consider(completed, frame.cost(completed));
        if (suffix == basis.moves.size()) continue;
        Cost skip = std::max(node.bound, node.paid + lower(suffix, node.residual));
        if (skip < answer.value) queue.push({suffix, node.paid, skip, node.residual, node.completed});
        Cost take = std::max(node.bound, paid + lower(suffix, residual));
        if (take < answer.value) queue.push({suffix, paid, take, residual, completed});
    }
    answer.certified = true;
    return answer;
}

void emit(const Code& code, const Geometry* geometry, const std::vector<int>& llr,
          Word sent, Word information, int64_t budget, int64_t prep_charge) {
    int64_t start = cpu_ns();
    Frame frame(code, llr);
    Answer answer{0, 0, 0, true};
    if (frame.target) {
        Basis basis(code, frame);
        int64_t deadline = start + budget - prep_charge - 60000;
        answer = geometry ? clustered(code, frame, basis, *geometry, deadline) : gcd(frame, basis, deadline);
    }
    Word decoded = frame.hard ^ answer.correction;
    bool valid = true;
    for (Word row : code.checks) valid &= !parity(row & decoded);
    int64_t elapsed = cpu_ns() - start + prep_charge;
    Word errors = sent ^ decoded;
    std::cout << (geometry ? "clustered" : "gcd") << ',' << elapsed << ',' << valid << ','
              << !!errors << ',' << count(errors & information) << ',' << count(errors) << ','
              << answer.value << ',' << answer.work << ',' << answer.certified << '\n';
}

int main() {
    int n, rows, frames;
    int64_t budget;
    std::string input;
    if (!(std::cin >> n >> rows >> frames >> budget >> input) || n < 1 || n > 128 ||
        rows < 1 || rows > 64 || frames < 1 || budget < 65000) return 1;
    Word information = parse_word(input);
    std::vector<Word> checks;
    for (int i = 0; i < rows; ++i) {
        if (!(std::cin >> input)) return 1;
        checks.push_back(parse_word(input));
    }
    int64_t start = cpu_ns();
    Code code(n, checks);
    int64_t common = cpu_ns() - start;
    start = cpu_ns();
    Geometry geometry(code);
    int64_t extra = cpu_ns() - start;
    int64_t gcd_prep = (common + frames - 1) / frames;
    int64_t clustered_prep = (common + extra + frames - 1) / frames;
    std::cout << "arm,cpu_ns,valid,frame_error,info_errors,bit_errors,objective,work,certified\n";
    std::vector<int> llr(n);
    for (int i = 0; i < frames; ++i) {
        if (!(std::cin >> input)) return 1;
        Word sent = parse_word(input);
        if ((sent & ~code.all) || code.syndrome(sent)) return 1;
        for (int& x : llr) if (!(std::cin >> x)) return 1;
        if (i % 2 == 0) {
            emit(code, &geometry, llr, sent, information, budget, clustered_prep);
            emit(code, nullptr, llr, sent, information, budget, gcd_prep);
        } else {
            emit(code, nullptr, llr, sent, information, budget, gcd_prep);
            emit(code, &geometry, llr, sent, information, budget, clustered_prep);
        }
    }
}
