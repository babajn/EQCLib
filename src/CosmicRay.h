#ifndef EQC_COSMIC_RAY_H
#define EQC_COSMIC_RAY_H

#include <math.h>
#include "EQCDataStructure.h"

static inline double CEQCosmicRayScale(const StructEQCData *state){
    return state->useCosmicRayScale ? state->cosmicRayScale : state->X0;
}

static inline bool CEQValidCosmicRayScale(const StructEQCData *state){
    return !state->useCosmicRayScale ||
           (isfinite(state->cosmicRayScale) && state->cosmicRayScale >= 0.0);
}

static inline double CEQScaleCosmicRayAndSoftXray(
    const StructEQCData *state, double cosmicRayRate, double softXrayRate){
    const double cosmicRayScale = CEQCosmicRayScale(state);
    /* Keep the combined term's evaluation order at the legacy scales. */
    if(cosmicRayScale == state->X0)
        return state->X0*(cosmicRayRate + softXrayRate);
    return cosmicRayScale*cosmicRayRate + state->X0*softXrayRate;
}

void InitializeCosmicRayIonization(int Check);
double CosmicRayIonizationRateHI(double xe);
double CosmicRayIonizationRateDI(double xe);
double CosmicRayIonizationRateH2(double xe);
double CEQH2CosmicRayDissociationRate(double X0);
double CosmicRayIonizationRateHeI(double xe);
double CosmicRayIonizationRateCI(double xe);
double CosmicRayIonizationRateOI(double xe);
double CosmicRayIonizationRateSiI(double xe);
double CosmicRayIonizationRateSiII(double xe);
double CosmicRayIonizationRateCO(double xe);
//double CosmicRayHeating(double nH);
double TotalCosmicRayHeatingRate(StructEQCData *PhydroPP);
double TotalCosmicRayHeatingRateFixed(double nH, double X0);

#endif
