#include <Arduino.h>
#include "app/App.hpp"
#include "text/TextAlignments.hpp"

App::App(Display &display, Page *const *pages, size_t pageCount, const Binding *bindings, size_t bindingCount)
    : display(display), pages(pages), pageCount(pageCount), bindings(bindings), bindingCount(bindingCount),
      animation(LCD_CHAR_PER_LINE, LCD_LINES) {}

void App::begin() {
  weights = createWeightTable(LCD_CHAR_PER_LINE, LCD_LINES, H_TEXT_ALIGNMENT, V_TEXT_ALIGNMENT);
}

void App::switchTo(size_t index, const Transition &transition) {
  current = index;
  animation.start(transition);
  log_i("Page: %d", current);
}

void App::nextPage() {
  switchTo((current + 1) % pageCount, { ANIMATION_NEXT_PAGE_TYPE, ANIMATION_NEXT_PAGE_FRAMES });
}

void App::previousPage() {
  switchTo((current + pageCount - 1) % pageCount, { ANIMATION_PREVIOUS_PAGE_TYPE, ANIMATION_PREVIOUS_PAGE_FRAMES });
}

void App::showPage(const Page &page, const Transition &transition) {
  for (size_t i = 0; i < pageCount; i++) {
    if (pages[i] == &page) {
      if (i != current) switchTo(i, transition);
      return;
    }
  }
  log_e("Page is not in the list");
}

void App::handle(const ButtonEvent &event) {
  if (pages[current]->onButton(event)) return;
  for (size_t i = 0; i < bindingCount; i++) {
    if (bindings[i].button == event.button && bindings[i].press == event.press) bindings[i].action(*this);
  }
}

uint8_t App::longPressButtons() const {
  uint8_t mask = pages[current]->longPressButtons();
  for (size_t i = 0; i < bindingCount; i++) {
    if (bindings[i].press == Press::Long) mask |= buttonBit(bindings[i].button);
  }
  return mask;
}

void App::render(const tm &now) {
  char text[SCREEN_TEXT_SIZE] = "";
  char screen[SCREEN_TEXT_SIZE] = "";
  pages[current]->text(now, text, sizeof(text));
  formatString(screen, text, LCD_CHAR_PER_LINE, LCD_LINES, weights);

  // If the text changed and no animation is running, start one
  if (animation.isEnded() && strcmp(screen, lastScreen) != 0) {
    animation.start(pages[current]->textChange());
  }

  if (!animation.isEnded()) {
    char frame[SCREEN_TEXT_SIZE] = "";
    animation.tick();
    animation.apply(frame, lastScreen, screen);
    display.show(frame);
    if (animation.isEnded()) strcpy(lastScreen, frame);
  }
}
