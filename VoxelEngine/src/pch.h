#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <memory>
#include <iostream>
#include <print>
#include <algorithm>
#include <utility>
#include <functional>
#include <fstream>
#include <sstream>
#include <random>
#include <atomic>

#include <array>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <thread>
#include <mutex>
#include <chrono>

#include <cstdint>

#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtx/hash.hpp"
#include "glm/gtc/noise.hpp"

#ifdef OGL_WINDOWS
#include <Windows.h>
#endif