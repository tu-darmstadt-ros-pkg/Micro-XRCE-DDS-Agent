// Copyright 2026 Team Hector, TU Darmstadt.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef UXR_AGENT_LOGGER_FMTOSTREAM_HPP_
#define UXR_AGENT_LOGGER_FMTOSTREAM_HPP_

#include <uxr/agent/config.hpp>

// fmt >= 9 (system spdlog >= 1.11, e.g. Ubuntu 26.04) no longer formats types through their
// operator<< automatically: each logged type needs a formatter based on fmt::ostream_formatter.
// UXR_AGENT_FMT_OSTREAM(Type) declares it; use it at global scope after the type's definition.
#ifdef UAGENT_LOGGER_PROFILE
#include <spdlog/fmt/ostr.h>
#endif // ifdef UAGENT_LOGGER_PROFILE

#if defined(UAGENT_LOGGER_PROFILE) && defined(FMT_VERSION) && FMT_VERSION >= 90000
#define UXR_AGENT_FMT_OSTREAM(Type) \
    template<> struct fmt::formatter<Type> : fmt::ostream_formatter {}
#else
#define UXR_AGENT_FMT_OSTREAM(Type) static_assert(true, "")
#endif // if defined(UAGENT_LOGGER_PROFILE) && defined(FMT_VERSION) && FMT_VERSION >= 90000

#endif // UXR_AGENT_LOGGER_FMTOSTREAM_HPP_
