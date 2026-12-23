// Copyright 2026 the V8 project authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// GNU/Hurd implementation of the OS hooks that platform-linux.cc provides on
// Linux. The Hurd's procfs has no /proc/self/maps yet, so the map-walking
// hooks return empty results.

#include "src/base/platform/platform-posix-time.h"
#include "src/base/platform/platform-posix.h"
#include "src/base/platform/platform.h"

#include <optional>
#include <vector>

namespace v8 {
namespace base {

TimezoneCache* OS::CreateTimezoneCache() {
  return new PosixDefaultTimezoneCache();
}

void OS::SignalCodeMovingGC() {
  // Support for ll_prof.py: needs /proc/self/maps, unavailable on Hurd.
}

void OS::AdjustSchedulingParams() {}

std::vector<OS::SharedLibraryAddress> OS::GetSharedLibraryAddresses() {
  // /proc/self/maps is not available on the Hurd yet.
  return {};
}

std::optional<OS::MemoryRange> OS::GetFirstFreeMemoryRangeWithin(
    OS::Address boundary_start, OS::Address boundary_end, size_t minimum_size,
    size_t alignment) {
  // No view of existing mappings without /proc/self/maps; callers fall back
  // to their own placement strategy.
  return std::nullopt;
}

}  // namespace base
}  // namespace v8
