/* XMRig
 * Copyright 2010      Jeff Garzik <jgarzik@pobox.com>
 * Copyright 2012-2014 pooler      <pooler@litecoinpool.org>
 * Copyright 2014      Lucas Jones <https://github.com/lucasjones>
 * Copyright 2014-2016 Wolf9466    <https://github.com/OhGodAPet>
 * Copyright 2016      Jay D Dee   <jayddee246@gmail.com>
 * Copyright 2017-2018 XMR-Stak    <https://github.com/fireice-uk>, <https://github.com/psychocrypt>
 * Copyright 2018-2026 SChernykh   <https://github.com/SChernykh>
 * Copyright 2016-2026 XMRig       <https://github.com/xmrig>, <support@xmrig.com>
 *
 *   This program is free software: you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation, either version 3 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef XMRIG_TICKINGCOUNTER_H
#define XMRIG_TICKINGCOUNTER_H


#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <vector>


template <class T> class TickingCounter
{
public:
    inline TickingCounter(size_t tickTime, size_t maxSeconds = 0) : m_tickTime(tickTime), m_limit(maxSeconds / tickTime) {}


    inline double calc(size_t seconds) const
    {
        const size_t ticks = seconds / m_tickTime;
        const size_t size  = std::min(ticks, m_data.size());

        if (size == 0) {
            return 0.0;
        }

        // After wrapping, the newest samples are just before the next write position.
        const size_t head = std::min(size, m_pos);
        const auto pos    = m_data.begin() + m_pos;

        uint64_t count = std::accumulate(pos - head, pos, uint64_t(0));
        count = std::accumulate(m_data.end() - (size - head), m_data.end(), count);

        return count ? static_cast<double>(count) / (ticks * m_tickTime * 1000) : 0.0;
    }


    inline size_t tickTime() const { return m_tickTime; }
    inline void add(T count)       { m_pending += count; }


    inline void tick()
    {
        if (m_limit && !m_pending && m_data.empty()) {
            return;
        }

        if (m_limit && m_data.size() == m_limit) {
            m_data[m_pos++] = m_pending;

            if (m_pos == m_limit) {
                m_pos = 0;
            }
        }
        else {
            if (m_limit && m_data.size() == m_data.capacity()) {
                m_data.reserve(std::min(m_limit, m_data.size() * 2 + 1));
            }

            m_data.push_back(m_pending);
        }

        m_pending = 0;
    }

private:
    size_t m_tickTime;
    size_t m_limit;
    size_t m_pos            = 0;
    std::vector<T> m_data;
    T m_pending             = 0;
};


#endif /* XMRIG_TICKINGCOUNTER_H */
