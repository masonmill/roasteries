#include <algorithm>
#include <cstdint>

#include "util.h"

std::vector<int> assign(const std::vector<Roastery>& roasteries,
                        const std::vector<Cafe>& cafes, int range) {
  const size_t NUM_CAFES = cafes.size();
  const size_t NUM_ROASTERIES = roasteries.size();
  const int64_t SQUARED_RANGE = (int64_t)range * (int64_t)range;

  std::vector<int> result(NUM_CAFES, -1);
  if (NUM_ROASTERIES == 0) {
    return result;
  }

  int64_t min_x = INT64_MAX, min_y = INT64_MAX;
  int64_t max_x = INT64_MIN, max_y = INT64_MIN;
  for (const Roastery& roastery : roasteries) {
    min_x = std::min<int64_t>(min_x, roastery.x);
    max_x = std::max<int64_t>(max_x, roastery.x);
    min_y = std::min<int64_t>(min_y, roastery.y);
    max_y = std::max<int64_t>(max_y, roastery.y);
  }

  int64_t cell_size = std::max(range, 1);
  int64_t num_cols = (max_x - min_x) / cell_size + 1;
  int64_t num_rows = (max_y - min_y) / cell_size + 1;

  auto cell_index = [](int64_t offset, int64_t cell_size) -> int64_t {
    if (offset >= 0) {
      return offset / cell_size;
    }
    return -((-offset + cell_size - 1) / cell_size);
  };

  struct GridEntry {
    int x;
    int y;
    int roastery_idx;
  };
  std::vector<std::vector<GridEntry>> cells(num_cols * num_rows);
  for (size_t i = 0; i < NUM_ROASTERIES; i++) {
    const Roastery& roastery = roasteries[i];
    const int64_t col = (roastery.x - min_x) / cell_size;
    const int64_t row = (roastery.y - min_y) / cell_size;
    cells[row * num_cols + col].push_back({roastery.x, roastery.y, (int)i});
  }

  for (size_t i = 0; i < NUM_CAFES; i++) {
    const int64_t cafe_x = cafes[i].x;
    const int64_t cafe_y = cafes[i].y;
    const int64_t cafe_col = cell_index(cafe_x - min_x, cell_size);
    const int64_t cafe_row = cell_index(cafe_y - min_y, cell_size);

    const int64_t first_row = std::max<int64_t>(cafe_row - 1, 0);
    const int64_t last_row = std::min<int64_t>(cafe_row + 1, num_rows - 1);
    const int64_t first_col = std::max<int64_t>(cafe_col - 1, 0);
    const int64_t last_col = std::min<int64_t>(cafe_col + 1, num_cols - 1);

    int64_t best_key = INT64_MAX;

    for (int64_t row = first_row; row <= last_row; row++) {
      for (int64_t col = first_col; col <= last_col; col++) {
        for (const GridEntry& roastery : cells[row * num_cols + col]) {
          const int64_t x_diff = cafe_x - roastery.x;
          const int64_t y_diff = cafe_y - roastery.y;
          const int64_t squared_distance = x_diff * x_diff + y_diff * y_diff;

          const int64_t key = (squared_distance << 15) | roastery.roastery_idx;
          best_key = std::min(best_key, key);
        }
      }
    }

    const int64_t best_distance = best_key >> 15;
    if (best_key != INT64_MAX && best_distance <= SQUARED_RANGE) {
      result[i] = (int)(best_key & 0x7FFF);
    }
  }

  return result;
}