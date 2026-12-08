#ifndef _NS_READER_H
#define _NS_READER_H
#include "Configurator/config_bco.hpp"
#include "fuka_release.h"
#if FUKA_EXPORTERS_V3
#include "FUKA_Solvers/NS_XCTS/utilities/NS_XCTS_exporter.hpp"
#else
#include "Solvers/ns_3d_xcts/ns_exporter.hpp"
#endif
#include "kadath_adapted.hpp"

#ifdef _STANDALONE_
#include <iostream>
#include "readers/load_data_utilities.h"
#else
#include <cctk.h>
#include <cctk_Arguments.h>
#include <cctk_Parameters.h>
#include <readers/load_data_utilities.h>
#endif

namespace NS_READER {
using config_t =
    Kadath::FUKA_Config::kadath_config_boost<Kadath::FUKA_Config::BCO_NS_INFO>;
using reader_t = Kadath::FUKA_Solvers::CFMS_NS_Exporter;

#ifdef _STANDALONE_
std::vector<reader_t::output_ary_t> ns_reader_interface(int const npoints,
                                                        double const* xx,
                                                        double const* yy,
                                                        double const* zz,
                                                        char const* filename);

#else
void ns_reader_interface(CCTK_ARGUMENTS);
#endif
}  // namespace NS_READER
#endif
