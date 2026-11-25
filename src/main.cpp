#include "obd2.h"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {

  std::cout << "=== OBD-II Decoder Testing ===\n\n";

  // RPM testing
  assert(decodeECUResponse({0x41, 0x0C, 0x2E, 0xE0}) == 3000.0f);
  assert(decodeECUResponse({0x41, 0x0C, 0x20, 0x00}) == 2048.0f);
  assert(decodeECUResponse({0x41, 0x0C, 0x00, 0x00}) == 0.0f);

  std::cout << "RPM tests passed\n";

  // Speed testing
  assert(std::fabs(decodeECUResponse({0x41, 0x0D, 0x64}) - 62.1371f) < 0.001f);
  assert(decodeECUResponse({0x41, 0x0D, 0x00}) == 0.0f);

  std::cout << "Speed tests passed\n";

  // MAP pressure testing
  float map = decodeECUResponse({0x41, 0x0B, 0xB4});
  assert(map == 180.0f);

  std::cout << "MAP tests passed\n";

  // BARO pressure testing
  float baro = decodeECUResponse({0x41, 0x33, 0x64});
  assert(baro == 100.0f);

  std::cout << "BARO tests passed\n";

  // Boost pressure testing
  assert(std::fabs(getBoostPSI(map, baro) - 11.60304f) < 0.001f);
  assert(getBoostPSI(100.0f, 100.0f) == 0.0f);
  assert(getBoostPSI(50.0f, 100.0f) < 0.0f);

  std::cout << "Boost tests passed\n";

  // Coolant temperature testing
  assert(std::fabs(decodeECUResponse({0x41, 0x05, 0x82}) - 194.0f) < 0.001f);
  assert(decodeECUResponse({0x41, 0x05, 0x28}) == 32.0f);

  std::cout << "Coolant tests passed\n";

  // Error testing
  std::cout << "\n=== Error Testing ===\n";

  // Invalid response mode
  assert(std::isnan(decodeECUResponse({0x42, 0x0C, 0x2E, 0xE0})));

  // Unsupported PID
  assert(std::isnan(decodeECUResponse({0x41, 0xFF, 0x64})));

  // Missing data
  assert(std::isnan(decodeECUResponse({0x41, 0x0C})));

  // Missing second RPM byte
  assert(std::isnan(decodeECUResponse({0x41, 0x0C, 0x2E})));

  // Empty response
  assert(std::isnan(decodeECUResponse({})));

  // Missing PID
  assert(std::isnan(decodeECUResponse({0x41})));

  std::cout << "Error tests passed\n";

  std::cout << "\n=== All Tests Passed ===\n";

  return 0;
}