#ifndef DOCTORL_H
#define DOCTORL_H


#define STATUS_DOCTOR_RUNNING                   0 
#define STATUS_CATCHING_RUNNING_0               1

#define DOCTOR_SPEED 0x0200
#define DOCTOR_CATCHING_DISTANCE 20

#define DOCTOR_PATIENT_AVAILABLE_TO_BE_SAVED 0
#define DOCTOR_PATIENT_NOT_AVAILABLE_TO_BE_SAVED 1
#define DOCTOR_PATIENT_DEINTEGRATING 255

void doctorLogicInit(int i);

void doctorLogicUpdate(int i);

void doctorKillLogic(int i);

void doctorUpdateScenesLogic(int i);

void doctorUpdateScenesLogicCore(int i);

void doctorUpdateScenesLogicCoreCatching(int i);

#endif
