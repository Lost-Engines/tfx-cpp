#include "hud_glass.h"
#include <algorithm>
#include "render/integer_polygon.h"
#include "render/pattern_raster.h"

namespace tfx::cockpit {

void draw_hud_glass(render::framebuffer &target, vec2<int16_t> const &offset,
  render::framebuffer *const coverage) {
  std::array<vec2<int16_t>, 6> vertices{{{86, 8}, {93, 0}, {228, 0}, {235, 8}, {235, 97}, {86, 97}}};
  for(auto &vertex : vertices) {
    vertex.x = math::signed_word(static_cast<uint16_t>(vertex.x + offset.x));
    vertex.y = math::signed_word(static_cast<uint16_t>(vertex.y + offset.y));
  }
  auto spans{render::integer_polygon_spans(vertices, {0, 0}, {319, 199}, render::polygon_facing::unchecked)};
  // Native 0xb9e50 steps the clipped chamfers with an integer slope.
  if(!spans.empty() && spans.front().row < 8 + offset.y) {
    auto const first{spans.front()};
    int const last_row{std::min(8 + offset.y, static_cast<int>(spans.back().row))};
    auto const &last{spans[static_cast<unsigned int>(last_row - first.row)]};
    int const height{last_row - first.row};
    int const left_step{height ? (last.left - first.left) / height : 0};
    int const right_step{height ? (last.right - first.right) / height : 0};
    for(auto &span : spans) {
      if(span.row >= 8 + offset.y) break;
      int const row{span.row - first.row};
      span.left = static_cast<int16_t>(first.left + row * left_step);
      span.right = static_cast<int16_t>(first.right + row * right_step);
    }
  }
  uint16_t seed{0};
  render::pattern_polygon(target, seed, spans, 15, 11);
  render::pattern_polygon(target, seed, spans, 128, 12);
  if(coverage) render::pattern_polygon(*coverage, seed, spans, 255, -1);
}

} // namespace tfx::cockpit
