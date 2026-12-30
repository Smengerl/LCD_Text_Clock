#pragma once
#include <time.h>

#include "animation/TextAnimation.hpp"
#include "display/Display.hpp"
#include "input/Buttons.hpp"
#include "pages/Page.hpp"

class App;

/** What a button does. A function without captures or a lambda like [](App &app) { app.nextPage(); } */
using Action = void (*)(App &app);

struct Binding {
  Button button;
  Press press;
  Action action;
};

/** Connects pages, buttons, animation and display */
class App {
  public:
    App(Display &display, Page *const *pages, size_t pageCount, const Binding *bindings, size_t bindingCount);

    void begin();

    void nextPage();
    void previousPage();
    /** Shows the page, which must be in the list given to the constructor */
    void showPage(const Page &page, const Transition &transition);

    /** The shown page gets the event first, then the bindings */
    void handle(const ButtonEvent &event);

    /** Buttons with a long press on the shown page or in the bindings, see Buttons::update() */
    uint8_t longPressButtons() const;

    /** Draws the next frame if the text changed or an animation runs */
    void render(const tm &now);
    bool animating() const { return !animation.isEnded(); }

  private:
    void switchTo(size_t index, const Transition &transition);

    Display &display;
    Page *const *pages;
    size_t pageCount;
    const Binding *bindings;
    size_t bindingCount;
    size_t current = 0;

    TextAnimation animation;
    uint8_t *weights = nullptr;                  // for the text layout
    char lastScreen[SCREEN_TEXT_SIZE] = "";      // screen after the last finished animation
};
