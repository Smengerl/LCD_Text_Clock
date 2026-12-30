#include "animation/Effects.hpp"

char effects::write(const Cell &cell, const Step &step) {
  float percentage = (float)step.frame / (float)step.total;
  return cell.index < step.length * percentage ? cell.to : 0;
}

char effects::overlayLeft(const Cell &cell, const Step &step) {
  return cell.column >= ((float)step.remaining / (float)step.total) * step.width ? cell.to : cell.from;
}

char effects::overlayRight(const Cell &cell, const Step &step) {
  return cell.column <= ((float)step.frame / (float)step.total) * step.width ? cell.to : cell.from;
}

char effects::matrix(const Cell &cell, const Step &step) {
  // Roll through the characters between old and new, one per frame, until the new one is reached
  int16_t distance = cell.to - cell.from;
  if (distance > 0 && step.frame < distance) return cell.to - step.remaining;
  if (distance < 0 && step.frame < -distance) return cell.to + step.remaining;
  return cell.to;
}
