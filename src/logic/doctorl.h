#ifndef DOCTORL_H
#define DOCTORL_H


#define STATUS_DOCTOR_RUNNING                   0 
#define STATUS_CATCHING_RUNNING_0               1
#define STATUS_CATCHING_RUNNING_1               2

#define DOCTOR_SPEED 0x0120


void doctorLogicInit(int i);

void doctorLogicUpdate(int i);

void doctorKillLogic(int i);

void doctorUpdateScenesLogic(int i);

void doctorUpdateScenesLogicCore(int i);

void doctorUpdateScenesLogicCoreCatching(int i);

#endif
