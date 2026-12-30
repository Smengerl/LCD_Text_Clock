#include <string.h>
#include "animation/TextAnimation.hpp"

void TextAnimation::start(const Transition &transition) {
  effect = transition.effect;
  remaining = total = transition.frames;
}

void TextAnimation::stop() {
  remaining = total = 0;
}

void TextAnimation::tick() {
  if (remaining > 0) remaining--;
}

bool TextAnimation::isEnded() const {
  return remaining == 0;
}

void TextAnimation::apply(char *dest, const char *from, const char *to) const {
  const size_t fromLength = strlen(from);
  const size_t toLength = strlen(to);
  const Step step = { (uint16_t)(total - remaining), remaining, total, width, height, (uint16_t)toLength };

  for (uint16_t i = 0; i < width * height; i++) {
    uint8_t line = i / width;
    // The memory of a 4 line display holds the lines in the order 1, 3, 2, 4
    if (height == 4 && (line == 1 || line == 2)) line = 3 - line;
    const Cell cell = { i, (uint8_t)(i % width), line,
                        i < fromLength ? from[i] : (char)0, i < toLength ? to[i] : (char)0 };
    dest[i] = (remaining == 0 || effect == nullptr) ? cell.to : effect(cell, step);
  }
}
