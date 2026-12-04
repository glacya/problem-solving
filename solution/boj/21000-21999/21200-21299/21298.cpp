// BOJ 21298 - 하이퍼 배열 돌리기
// 난이도: Diamond IV
// 푼 날짜: 2026-11-30
// https://www.acmicpc.net/problem/21298

#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <map>
#include <cstring>
#include <tuple>
#include <cmath>
#include <type_traits>

using namespace std;
using ll = long long;
using ld = long double;

array<int, 11> axes;
ll arr1[111111];
ll arr2[111111];
bool arr_dir = true;

vector<ll> swap_vector(11, 0);
bool swap_dirty = false;

// BOJ 21298, with a little help of Claude AI for ease of implementation.

template <typename B>
pair<int, int> iteration_range(const B &b) {
    if constexpr (is_integral_v<B>) {
        return {0, static_cast<int>(b) - 1};
    }
    else {
        return {static_cast<int>(b.first), static_cast<int>(b.second)};
    }
}

template <typename B, typename Func>
bool stacked_iteration_impl(int depth, const array<B, 11> &bounds,
    array<int, 11> &indices, Func &func) {

    if (depth < 11) {
        const auto [lo, hi] = iteration_range(bounds[depth]);
        for (int i = lo; i <= hi; i++) {
            indices[depth] = i;

            // 하위 depth의 func가 false를 반환하면 이 depth의 루프를 break한다.
            if (!stacked_iteration_impl(depth + 1, bounds, indices, func))
                break;
        }
    }

    // 이 depth의 하위 루프가 모두 끝난 뒤 호출된다 (depth == 11이면 가장 안쪽 루프 본문).
    return func(depth, indices);
}

// 11중첩 for loop를 재귀로 대체한다.
// depth  : 시작 depth (보통 0)
// bounds : 각 축의 범위.
//          - array<int, 11>            : depth번째 루프는 [0, bounds[depth]) 범위를 돈다.
//          - array<pair<int, int>, 11> : depth번째 루프는 first <= i <= second 범위를 돈다.
// func   : bool func(int depth, const array<int, 11> &indices) 형태.
//          모든 depth에서 호출되며, 어떤 depth에서 무엇을 할지는 func가 결정한다.
//          - depth == 11 : 가장 안쪽 루프 본문 (indices[0..10] 모두 유효)
//          - depth == d  : d번째 루프가 한 바퀴를 다 돈 직후 (indices[0..d-1]이 유효)
//          예) depth == 10에서 "\n"을 출력하면 w 루프가 끝날 때마다 줄바꿈이 된다.
//          반환값 (bool):
//          - true  : 계속 진행
//          - false : depth - 1번째 루프(indices[depth - 1]을 돌리는 루프)를 break.
//                    그 바깥 루프들은 계속 진행된다.
//          주의: depth에서의 호출은 indices[depth - 1] 값에 대한 하위 작업이 "끝난 뒤"이므로,
//                false를 반환해도 현재 indices[depth - 1]에 대한 작업은 이미 수행된 상태다.
// B      : bounds의 원소 타입 (인자에서 자동 추론).
template <typename B, typename Func>
void stacked_iteration(const array<B, 11> &bounds, Func &&func) {
    array<int, 11> indices{};
    stacked_iteration_impl(0, bounds, indices, func);
}

ll& access_arr(ll *arr, const array<int, 11> &indices, const array<int, 11> &axes) {
    int index = 0;

    for (int i = 0; i < 11; i++) {
        index = index * axes[i] + indices[i];
    }

    return arr[index];
}

pair<ll*, ll*> src_dst() {
    if (arr_dir) {
        return make_pair(arr1, arr2);
    }
    else {
        return make_pair(arr2, arr1);
    }
}

void apply_swap_vector() {
    if (!swap_dirty) return;

    // cout << "Applying swap vector..\n";

    // for (int i = 0; i < 11; i++) {
    //     cout << swap_vector[i] << " ";
    // }
    // cout << "\n";

    auto [src_arr, dst_arr] = src_dst();

    array<int, 11> new_axes;

    for (int i = 0; i < 11; i++) {
        new_axes[i] = axes[swap_vector[i]];
    }

    // cout << "OLD AXES:\n";
    // for (int i = 0; i < 11; i++) {
    //     cout << axes[i] << " ";
    // }

    // cout << "\nNEW AXES:\n";
    // for (int i = 0; i < 11; i++) {
    //     cout << new_axes[i] << " ";
    // }
    // cout << "\n";

    stacked_iteration(axes, [&new_axes, &src_arr, &dst_arr](int d, const array<int, 11> &indices) -> bool {
        if (d < 11) return true;

        array<int, 11> new_indices;

        for (int i = 0; i < 11; i++) {
            new_indices[i] = indices[swap_vector[i]];
        }

        access_arr(dst_arr, new_indices, new_axes) = access_arr(src_arr, indices, axes);
        
        return true;
    });

    axes = new_axes;
    swap_vector = vector<ll>(11, 0);

    for (int i = 0; i < 11; i++)
        swap_vector[i] = i;

    swap_dirty = false;
    arr_dir = !arr_dir;
}

pair<int, int> find_axes_by_op(int op_index) {
    int i1 = -1, i2 = -1;

    for (int i = 0; i < 11; i++) {
        int elem_this = 10 - i;

        if (op_index < elem_this) {
            i1 = i;
            i2 = i + op_index + 1;
            break;
        }

        op_index -= elem_this;
    }

    return make_pair(i1, i2);
}

void swap_operation(const array<pair<int, int>, 11> &info, int axis) {
    // cout << "Swap operation.\n";

    auto [src_arr, _] = src_dst();

    stacked_iteration(info, [&info, &axis, &src_arr](int d, const array<int, 11> &indices) -> bool {
        if (d == 11) {
            // SWAP!!
            array<int, 11> swapped_indices(indices);
            swapped_indices[axis] = info[axis].first + info[axis].second - indices[axis];
            swap(access_arr(src_arr, swapped_indices, axes), access_arr(src_arr, indices, axes));
        }
        
        if (d - 1 == axis) {
            int bound_sum = info[axis].first + info[axis].second;
            if ((indices[axis] + 1) * 2 >= bound_sum) {
                return false;
            }
        }

        return true;
    });
}

void rotation_operation(const array<pair<int, int>, 11> &info, int axis1, int axis2) {
    auto [src_arr, dst_arr] = src_dst();
    memcpy(dst_arr, src_arr, sizeof(arr1));

    // cout << "Rotation: " << info[axis1].first << ", " << info[axis1].second << " X " << info[axis2].first << ", " << info[axis2].second << "\n";

    stacked_iteration(info, [&info, &axis1, &axis2, &src_arr, &dst_arr](int d, const array<int, 11> &indices) -> bool {
        if (d < 11) return true;

        auto [m1, m2] = info[axis1];
        auto [n1, n2] = info[axis2];
        int i1 = indices[axis1];
        int i2 = indices[axis2];

        array<int, 11> next_indices(indices);

        int ring_number = min(min(i1 - m1, i2 - n1), min(m2 - i1, n2 - i2));
        bool m_min_side = ring_number == (i1 - m1);
        bool m_max_side = ring_number == (m2 - i1);
        bool n_min_side = ring_number == (i2 - n1);
        bool n_max_side = ring_number == (n2 - i2);

        if (m_min_side && !n_max_side) {
            next_indices[axis2]++;
        }
        else if (n_max_side && !m_max_side) {
            next_indices[axis1]++;
        }
        else if (m_max_side && !n_min_side) {
            next_indices[axis2]--;
        }
        else {
            next_indices[axis1]--;
        }

        // cout << "Move (" << i1 << ", " << i2 << ") to (" << next_indices[axis1] << ", " << next_indices[axis2] << ")\n";
        access_arr(dst_arr, next_indices, axes) = access_arr(src_arr, indices, axes);

        return true;
    });

    arr_dir = !arr_dir;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    memset(arr1, 0, sizeof(arr1));
    memset(arr2, 0, sizeof(arr2));

    for (int i = 0; i < 11; i++)
        cin >> axes[i];

    stacked_iteration(axes, [](int d, const array<int, 11> &indices) -> bool {
        if (d == 11)
            cin >> access_arr(arr1, indices, axes);

        return true;
    });

    int operations;
    cin >> operations;

    for (int i = 0; i < 11; i++) {
        swap_vector[i] = i;
    }

    for (int _op = 0; _op < operations; _op++) {
        int op;
        cin >> op;

        if (op >= 1 && op <= 66) {
            // Translate the matrix by hands.
            array<pair<int, int>, 11> info;

            for (int i = 0; i < 11; i++) {
                int x;
                cin >> x;
                info[i].first = x - 1;
            }

            for (int i = 0; i < 11; i++) {
                int x;
                cin >> x;
                info[i].second = x - 1;
            }

            // Before processing operation, apply affine matrix.
            apply_swap_vector();

            if (op <= 11) {
                // Swap operation.
                swap_operation(info, op - 1);
            }
            else {
                // Rotation operation.
                auto [i1, i2] = find_axes_by_op(op - 12);
                rotation_operation(info, i1, i2);
            }
        }
        else {
            // Update affine matrix.
            swap_dirty = true;

            auto [i1, i2] = find_axes_by_op(op - 67);

            // swap(axes[i1], axes[i2]);
            swap(swap_vector[i1], swap_vector[i2]);
        }

        // cout << "=====STATE=====\n";
        // stacked_iteration(axes, [](int d, const array<int, 11> &indices) -> bool {
        //     auto [src_arr, _] = src_dst();
        //     if (d == 11) cout << access_arr(src_arr, indices, axes) << " ";
        //     else if (d == 10) cout << "\n";

        //     return true;
        // });

        // cout << "DIMENSIONS:\n";
        // for (auto v: axes) cout << v << " ";
        // cout << "\n";

    }

    apply_swap_vector();

    auto [src_arr, _] = src_dst();

    for (auto v: axes) cout << v << " ";
    cout << "\n";

    stacked_iteration(axes, [&src_arr](int d, const array<int, 11> &indices) -> bool {
        if (d == 11) cout << access_arr(src_arr, indices, axes) << " ";
        else if (d == 10) cout << "\n";

        return true;
    });
}
