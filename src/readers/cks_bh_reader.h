#ifndef _CKS_BH_READER_H
#define _CKS_BH_READER_H
#include "Configurator/config_bco.hpp"
#include "Solvers/KerrSchild/KerrSchild_exporter.hpp"

#ifdef _STANDALONE_
#include <iostream>
#include "readers/load_data_utilities.h"
#else
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#include <readers/load_data_utilities.h>
#endif

namespace CKS_BH_READER {
using config_t =
    Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BCO_KSBH_INFO>;
using reader_t = Kadath::FUKA_Solvers::CKS_BH_Exporter;

#ifdef _STANDALONE_
std::vector<reader_t::output_ary_t> cks_bh_reader_interface(
    int const npoints,
    double const* xx,
    double const* yy,
    double const* zz,
    char const* fn,
    double const interpolation_offset,
    int const interp_order,
    double const delta_r_rel);
#else
void cks_bh_reader_interface(CCTK_ARGUMENTS);
#endif
}  // namespace CKS_BH_READER
#endif
