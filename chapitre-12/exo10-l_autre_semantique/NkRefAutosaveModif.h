#pragma once

#include "NKCore/NkTypes.h"
#include "NKContainers/String/NkString.h"

namespace nkref {

class NkRefAutosaveModif {
public:
    explicit NkRefAutosaveModif(nkentseu::float32 interval = 60.0f) noexcept
        : m_interval(interval > 0.0f ? interval : 0.0f),
          m_elapsed(0.0f),
          m_changed(false) {}

    void Touch() noexcept {
        m_changed = true;
        m_elapsed = 0.0f;
    }

    bool Tick(nkentseu::float32 dt) noexcept {
        if (dt > 0.0f) {
            m_elapsed += dt;
        }
        return m_changed && m_elapsed >= m_interval;
    }

    void Saved() noexcept {
        m_changed = false;
        m_elapsed = 0.0f;
    }

    static nkentseu::NkString BackupPath(
        const nkentseu::NkString& documentPath) {
        if (documentPath.Empty()) {
            return nkentseu::NkString("planche-sans-nom.nkref.auto");
        }

        nkentseu::NkString result(documentPath);
        result.Append(".auto");
        return result;
    }

private:
    nkentseu::float32 m_interval;
    nkentseu::float32 m_elapsed;
    bool m_changed;
};

}
