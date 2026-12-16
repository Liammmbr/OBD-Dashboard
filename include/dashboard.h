#ifndef DASHBOARD_H
#define DASHBOARD_H

#ifdef __cplusplus
extern "C" {
#endif

void createDashboard(void);

void updateDashboard(float rpmValue, float boostPressureValue,
                     float coolantTempValue, float speedValue);

#ifdef __cplusplus
}
#endif

#endif