/**
 * file: importer.hh
 * author(s)/maintainer(s): 
 *  Samuel David Tootle <tootle@itp.uni-frankfurt.de>
 *  Ludwig Jens Papenfort <papenfort@th.physik.uni-frankfurt.de>
 * License: GPL
 *
 * The following is a minimal header file to include the necessary enumerators and function defintions
 * that reflect those used by the exporters included in the FUKA branch of Kadath.  This makes it
 * possible to only need to compile the Einstein Toolkit with the static libary stored in ${HOME_KADATH}/lib
 * without needing to include or compile with Kadath header files.  This is especially important
 * since features in FUKA require C++17, whereas, the toolkit is primarily based on C++11/14.
 * Therefore, this circumvents the need to compile with C++17 when compiling the Einstein Toolkit.
 */
#pragma once
#include <array>
#include <vector>

#ifndef _STANDALONE_
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>

// Start - New v2 definitions
template<typename reader_t, typename T>
void load_spacetime_data_pointwise(T& exported_vals, const size_t i, CCTK_ARGUMENTS) {
  DECLARE_CCTK_ARGUMENTS;
  DECLARE_CCTK_PARAMETERS;
  
  // FIXME this expects GXX to be conformally flat
  alp[i] = (puncture_lapse) ? 1. / std::sqrt(exported_vals[reader_t::OUTPUT_VARS::GXX]) : exported_vals[reader_t::OUTPUT_VARS::ALPHA];

  // we don't set beta
  betax[i] = 0;
  betay[i] = 0;
  betaz[i] = 0;

  gxx[i] = exported_vals[reader_t::OUTPUT_VARS::GXX];
  gxy[i] = exported_vals[reader_t::OUTPUT_VARS::GXY];
  gxz[i] = exported_vals[reader_t::OUTPUT_VARS::GXZ];
  gyy[i] = exported_vals[reader_t::OUTPUT_VARS::GYY];
  gyz[i] = exported_vals[reader_t::OUTPUT_VARS::GYZ];
  gzz[i] = exported_vals[reader_t::OUTPUT_VARS::GZZ];

  kxx[i] = exported_vals[reader_t::OUTPUT_VARS::KXX];
  kxy[i] = exported_vals[reader_t::OUTPUT_VARS::KXY];
  kxz[i] = exported_vals[reader_t::OUTPUT_VARS::KXZ];
  kyy[i] = exported_vals[reader_t::OUTPUT_VARS::KYY];
  kyz[i] = exported_vals[reader_t::OUTPUT_VARS::KYZ];
  kzz[i] = exported_vals[reader_t::OUTPUT_VARS::KZZ];
}

template<typename reader_t, typename T>
void load_NS_fluid_data_pointwise(T& exported_vals, const size_t i, CCTK_ARGUMENTS) {
  DECLARE_CCTK_ARGUMENTS;
  DECLARE_CCTK_PARAMETERS;
  int const npoints = cctk_lsh[0] * cctk_lsh[1] * cctk_lsh[2];

  rho[i] = exported_vals[reader_t::OUTPUT_VARS::RHO];
  eps[i] = exported_vals[reader_t::OUTPUT_VARS::EPS];
  press[i] = exported_vals[reader_t::OUTPUT_VARS::PRESS];

  vel[i] = exported_vals[reader_t::OUTPUT_VARS::VELX];
  vel[i + npoints] = exported_vals[reader_t::OUTPUT_VARS::VELY];
  vel[i + 2 * npoints] = exported_vals[reader_t::OUTPUT_VARS::VELZ];
}
#endif
// end V2 definitions

// Start Deprecated definitions
// enumeration for quantities to export to evolution codes
enum sim_vac_quants {
  ALPHA,
  BETAX,
  BETAY,
  BETAZ,
  GXX,
  GXY,
  GXZ,
  GYY,
  GYZ,
  GZZ,
  KXX,
  KXY,
  KXZ,
  KYY,
  KYZ,
  KZZ,
  NUM_VOUT
};

// chained enums together to include matter quantities
enum sim_matter_quants {
  RHO=NUM_VOUT,
  EPS,
  PRESS,
  VELX,
  VELY,
  VELZ,
  NUM_OUT
};

std::array<std::vector<double>,NUM_VOUT> KadathExportBH(int const npoints,
                                                        double const * xx, double const * yy, double const * zz,
                                                        char const * fn,
                                                        double const interpolation_offset, int const interp_order,
                                                        double const delta_r_rel);

std::array<std::vector<double>,NUM_OUT> KadathExportNS(int const npoints,
                                                        double const * xx, double const * yy, double const * zz,
                                                        char const * fn);

std::array<std::vector<double>,NUM_OUT> KadathExportBNS(int const npoints,
                                                        double const * xx, double const * yy, double const * zz,
                                                        char const * fn);

std::array<std::vector<double>,NUM_VOUT> KadathExportBBH(int const npoints,
                                                        double const * xx, double const * yy, double const * zz,
                                                        char const * fn,
                                                        double const interpolation_offset, int const interp_order,
                                                        double const delta_r_rel);

std::array<std::vector<double>,NUM_OUT> KadathExportBHNS(int const npoints,
                                                        double const * xx, double const * yy, double const * zz,
                                                        char const * fn,
                                                        double const interpolation_offset, int const interp_order,
                                                        double const delta_r_rel);

#ifdef _STANDALONE_
extern "C" void KadathImporter(const int npoints, std::string id_type, std::vector<double> xx, 
  std::vector<double> yy, std::vector<double> zz, const int interp_order = 8, const double interpolation_offset=0., const double delta_r_rel = 0.3); 
#endif
// End deprecated definitions