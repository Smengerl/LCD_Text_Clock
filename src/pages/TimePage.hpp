#pragma once
#include "pages/Page.hpp"

/** The time in words */
class TimePage : public Page {
  public:
    void text(const tm &now, char *out, size_t size) override;
};
