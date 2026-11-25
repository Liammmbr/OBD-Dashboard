#pragma once
#include <cstdint>
#include <vector>

extern float mapPressure;
extern float baroPressure;

float decodeRPM(uint8_t A, uint8_t B);
float getBoostPSI(float mapPressure, float baroPressure);
float decodeECUResponse(const std::vector<uint8_t> &response);
float decodeSpeed(uint8_t A);