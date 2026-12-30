#ifndef __EQCDATASTRUCTURE_H_INCLUDED__
#define __EQCDATASTRUCTURE_H_INCLUDED__
#include <stdbool.h>

enum EQCCIESupplementElement {
    EQC_CIE_N, EQC_CIE_NE, EQC_CIE_MG, EQC_CIE_S, EQC_CIE_CA, EQC_CIE_FE,
    EQC_CIE_SUPPLEMENT_COUNT
};

typedef struct StructEQCData_tag{
    int GlobalID;
    double t;
    double dt;
    double Mass;
    double Pos[3];
    double Vel[3];
    double Rho;
    double n[6];
    double nHeIII;
    double nCIII;
    double nOIII;
    double nSiIII;
    double nion[6];
    double natom[6];
    double nmol[2];
    double nel;
    double U;          // Inner energy of gas.
    double Du;
    double DQheat;
    double T;
    double invT;
    double logT;
    double Td;          // Positive dust temperature in K, otherwise use the library estimate.
    double Z;           // Total metal mass fraction. CIE uses 0.0134 as the solar reference.
    double Zd;          // Dust/Gas mass ratio
    double NLyn;        // Lymann photons (>13.6 eV) flux [/s/cm^2]
    double G0;          // FUV
    double X0;          // Soft X-ray scale and default cosmic-ray scale.
    double Nt;          // [H/cm^2]
    //double Kernel;      // Size of kernel. 0<- rij/Kernel ->2
    double MeanMolecularWeight;
    double DegreeOfFreedom;
    double Gamma;
    double Gm1;
    double GGm1;

    // heating rate [erg/s/cc]
    double H_tot;
    double H_PI;
    double H_PE;
    double H_CR;    
    double H_XR;    
    double H_H2;    

    // cooling rate, i.e. angular-integrated emission coefficient (= 4*pi*j) [erg/s/cc]
    double L_tot;
    double L_res;    
    double L_ff;    
    double L_HI;    
    double L_HeI;    
    double L_HeII;    
    double L_CII158;  
    double L_CI610;
    double L_CI370;
    double L_OIII;      // [O III] line cooling included in L_tot
    double L_OII;       // [O II] line cooling included in L_tot
    double L_OI63;      // [O I]63um 
    double L_OI146;     // [O I]146um
    double L_SiII35;
    double L_DustRec;
    double L_H2;
    double L_CO;
    
    // Halpha emission
    double L_Halpha;    

    // Hi 21cm
    // 4pi * line-integrated emissivity [erg/s/cc]
    double L_HI21cm;    
    // absorption coefficient [1/cm]
    double k_HI21cm;    

    double NHIuvb[2];    // H I column to each face of the slab [cm^-2]; zero is optically thin.
    double H_UVB;       // UV background photoionization heating [erg/s/cc].

    /* Gas-phase nuclei cm^-3 for the supplementary CIE term. If the flag is
       false, that term uses the solar mixture scaled by Z as before. */
    double nCIESupplement[EQC_CIE_SUPPLEMENT_COUNT];
    bool useCIESupplementAbundances;
    /* When false, X0 also scales cosmic rays. A true flag allows a separate
       finite, nonnegative cosmicRayScale, including zero. */
    bool useCosmicRayScale;
    double cosmicRayScale;
    /* Per-cell multiplier of the run's grain H2 formation coefficient.
       Zero uses the run coefficient unchanged. Otherwise supply a positive
       finite multiplier. The same multiplier applies to formation heating. */
    double h2FormationScale;
} StructEQCData;
#endif
