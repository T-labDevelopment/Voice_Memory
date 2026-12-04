#pragma once
#include <stdint.h>
struct AudioHooks {
  bool (*awaitStart)(); // worker signals prepared, awaits controller permission
  bool (*cancelled)();
  bool (*recordEnd)(); // normal MIC PTT release, not cancellation
  void (*progress)(uint32_t samples);
  void (*saving)();
};
