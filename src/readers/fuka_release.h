#ifndef _FUKA_RELEASE_H
#define _FUKA_RELEASE_H
// Selects the exporter headers of the FUKA release the thorn is built against.
// FUKA 3.0 moved the exporters from Solvers/<solver>/ to
// FUKA_Solvers/<SOLVER>_XCTS/utilities/ (same classes and interface) and
// defines FUKA_VERSION_MAJOR in its generated fuka_version.hpp; older releases
// do not define it (and releases before 2.4.2 have no fuka_version.hpp).
#if __has_include("FUKA_Solvers/utilities/fuka_version.hpp")
#include "FUKA_Solvers/utilities/fuka_version.hpp"
#endif
#if defined(FUKA_VERSION_MAJOR) && FUKA_VERSION_MAJOR >= 3
#define FUKA_EXPORTERS_V3 1
#else
#define FUKA_EXPORTERS_V3 0
#endif
#endif
