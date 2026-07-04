//
// RT64
//

#include "rt64_gbi_f3dwave.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "hle/rt64_interpreter.h"

#include "rt64_gbi_f3d.h"

namespace RT64 {
    namespace GBI_F3DWAVE {
        static bool wr64_gbi_trace_enabled() {
            static const bool enabled = std::getenv("WR64_GBI_TRACE") != nullptr;
            return enabled;
        }

        static void wr64_trace_f3dwave(const char *event, const DisplayList *dl) {
            if (!wr64_gbi_trace_enabled()) {
                return;
            }

            static uint32_t eventCount = 0;
            eventCount++;
            if (eventCount <= 80 || (eventCount % 500) == 0) {
                fprintf(stderr,
                    "[wr64-f3dwave] #%u event=%s w0=0x%08X w1=0x%08X\n",
                    eventCount, event, dl->w0, dl->w1);
            }
        }

        void vertex(State *state, DisplayList **dl) {
            wr64_trace_f3dwave("vtx", *dl);
            state->rsp->setVertex((*dl)->w1, (*dl)->p0(9, 7), (*dl)->p0(16, 8) / 5);
        }

        void tri1(State *state, DisplayList **dl) {
            wr64_trace_f3dwave("tri1", *dl);
            state->rsp->drawIndexedTri((*dl)->p1(16, 8) / 5, (*dl)->p1(8, 8) / 5, (*dl)->p1(0, 8) / 5);
        }

        void tri2(State *state, DisplayList **dl) {
            wr64_trace_f3dwave("tri2", *dl);
            state->rsp->drawIndexedTri((*dl)->p0(16, 8) / 5, (*dl)->p0(8, 8) / 5, (*dl)->p0(0, 8) / 5);
            state->rsp->drawIndexedTri((*dl)->p1(16, 8) / 5, (*dl)->p1(8, 8) / 5, (*dl)->p1(0, 8) / 5);
        }

        void quad(State *state, DisplayList **dl) {
            wr64_trace_f3dwave("quad", *dl);
            const uint8_t v0 = (*dl)->p1(24, 8) / 5;
            const uint8_t v1 = (*dl)->p1(16, 8) / 5;
            const uint8_t v2 = (*dl)->p1(8, 8) / 5;
            const uint8_t v3 = (*dl)->p1(0, 8) / 5;
            state->rsp->drawIndexedTri(v0, v1, v2);
            state->rsp->drawIndexedTri(v0, v2, v3);
        }

        void setup(GBI *gbi) {
            GBI_F3D::setup(gbi);

            gbi->map[F3DWAVE_G_UNKNOWN] = nullptr; // FIXME: Replaces a function set by base F3D with nothing until it's figured out.
            gbi->map[F3DWAVE_G_RDPHALF_1] = &GBI_F3D::rdpHalf1;
            gbi->map[F3DWAVE_G_RDPHALF_2] = &GBI_F3D::rdpHalf2;
            gbi->map[F3D_G_VTX] = vertex;
            gbi->map[F3D_G_TRI1] = tri1;
            gbi->map[F3DWAVE_G_TRI2] = &tri2;
            gbi->map[F3D_G_QUAD] = quad;
        }
    }
};
