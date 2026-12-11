#ifndef DASHBOARD_H
#define DASHBOARD_H

#ifdef __cplusplus
extern "C" {
#endif

void createDashboard(void);

void updateDashboard(float rpm, float boostPressure, float coolantTemp);

#ifdef __cplusplus
}
#endif

#endif