#include <cstdio>
#include <usearch/index.hpp>
#include <usearch/index_dense.hpp>

using namespace unum::usearch;

int main() {
    metric_punned_t metric(3, metric_kind_t::l2sq_k, scalar_kind_t::f32_k);

    index_dense_t index = index_dense_t::make(metric);
    float vec[3] = {0.1f, 0.3f, 0.2f};
    
    index.reserve(10);
    index.add(42, &vec[0]);
    auto results = index.search(&vec[0], 5);

    for (std::size_t i = 0; i != results.size(); ++i) {
        std::printf("Found matching key: %zu\n", get_key(results[i].member));
    }
    
    return 0;
}
