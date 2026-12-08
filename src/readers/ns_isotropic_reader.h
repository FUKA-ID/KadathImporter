#ifndef _NS_ISO_READER_H
#define _NS_ISO_READER_H
#include "Configurator/config_bco.hpp"
#include "fuka_release.h"
#if FUKA_EXPORTERS_V3
#include "FUKA_Solvers/NS_isotropic/ns_isotropic_exporter.hpp"
#else
#include "Solvers/ns_isotropic/ns_isotropic_exporter.hpp"
#endif
#include "kadath_adapted_polar.hpp"

#ifdef _STANDALONE_
#include <iostream>
#include "readers/load_data_utilities.h"
#else
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#include <readers/load_data_utilities.h>
#endif

namespace NS_ISO_READER {
using config_t = Kadath::FUKA_Config::kadath_config_boost<
    Kadath::FUKA_Config::BCO_ISO_NS_INFO>;
using reader_t = Kadath::FUKA_Solvers::CFMS_NS_ISO_Exporter;

#ifdef _STANDALONE_
std::vector<reader_t::output_ary_t> ns_isotropic_reader_interface(
    int const npoints,
    double const* xx,
    double const* yy,
    double const* zz,
    char const* filename);

#else
void ns_isotropic_reader_interface(CCTK_ARGUMENTS);
void ns_isotropic_reader__spherical_interface(CCTK_ARGUMENTS);
#endif
}  // namespace NS_ISO_READER
#endif
