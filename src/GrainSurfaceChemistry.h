#ifndef EQC_GRAIN_SURFACE_CHEMISTRY_H
#define EQC_GRAIN_SURFACE_CHEMISTRY_H

#include <stdbool.h>
#include "EQCDataStructure.h"

void InitializeGrainSurfaceChemistry(int Check);

double HIIRecombinationRateOnDust(double T, double G0, double ne, double Z);
double DIIRecombinationRateOnDust(double T, double G0, double ne, double Z);
double HeIIRecombinationRateOnDust(double T, double G0, double ne, double Z);
double CIIRecombinationRateOnDust(double T, double G0, double ne, double Z);
double OIIRecombinationRateOnDust(double T, double G0, double ne, double Z);
double SiIIRecombinationRateOnDust(double T, double G0, double ne, double Z);

/* Grain-surface recombination factors fixed by T, G0 and Zd. A fixed-charge
   search prepares them once per temperature and reuses them for every trial
   n_e. The D II and O II rates are fixed multiples of the H II rate. */
typedef enum {
    CEQ_GRAIN_HII, CEQ_GRAIN_HEII, CEQ_GRAIN_CII, CEQ_GRAIN_SIII, CEQ_GRAIN_ION_COUNT
} CEQGrainRecombinationIon;
typedef struct {
    bool prepared, enabled;
    double T, G0, Zd;
    double radiation;                              /* G0 sqrt(T) */
    double numerator[CEQ_GRAIN_ION_COUNT];         /* Rate at G0 = 0 [cm^3/s] */
    double temperatureFactor[CEQ_GRAIN_ION_COUNT]; /* C3 T^C4 */
    double secondExponent[CEQ_GRAIN_ION_COUNT];    /* C2 - C5 - C6 ln T */
} CEQGrainRecombinationCoefficients;
void CEQPrepareGrainRecombination(double T, double G0, double Zd, CEQGrainRecombinationCoefficients *grain);
/* Equal to the matching *RecombinationRateOnDust(T,G0,ne,Zd). grain may be NULL,
   unprepared, or prepared for another T, G0, Zd or run setting; the rate is then
   evaluated directly. */
double CEQGrainRecombinationRate(const CEQGrainRecombinationCoefficients *grain, CEQGrainRecombinationIon ion,
                                 double T, double G0, double ne, double Zd);

//double TotalDustCoolingRate(double T, double nH, double ne, double Z, double G0);
//double TotalDustCoolingRateHIIregion(double T, double nH, double ne, double Z, double G0);
double CoolingDustRecombination(StructEQCData *PhydroPP);
//double CoolingDustRecombination(double T, double nH, double ne, double Z, double G0, double Ntot);
double HeatingDustPhotoelectic(StructEQCData *PhydroPP);
//double HeatingDustPhotoelectic(double T, double nH, double ne, double Z, double G0, double Ntot);
double CoolingGasDustEnergyTransfer(double T, double Tdust, double nH, double Z);
double HeatingGasDustEnergyTransfer(double T, double Tdust, double nH, double Z);

double ApproximateDustTemperature(double Ntot, double G0);
double EffectiveDustTemperature(const StructEQCData *state);
double ApproximateDustToGasRatio(double T);

#endif
