/* XMRig
 * Copyright 2010      Jeff Garzik <jgarzik@pobox.com>
 * Copyright 2012-2014 pooler      <pooler@litecoinpool.org>
 * Copyright 2014      Lucas Jones <https://github.com/lucasjones>
 * Copyright 2014-2016 Wolf9466    <https://github.com/OhGodAPet>
 * Copyright 2016      Jay D Dee   <jayddee246@gmail.com>
 * Copyright 2017-2018 XMR-Stak    <https://github.com/fireice-uk>, <https://github.com/psychocrypt>
 * Copyright 2018-2027 SChernykh   <https://github.com/SChernykh>
 * Copyright 2016-2027 XMRig       <https://github.com/xmrig>, <support@xmrig.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */


#include "core/Controller.h"
#include "base/io/log/Log.h"
#include "base/io/log/Tags.h"
#include "core/config/Config.h"
#include "proxy/Proxy.h"


#ifdef XMRIG_FEATURE_HTTP
#   include "base/net/http/HttpContext.h"
#endif


#include <cassert>


xmrig::Controller::Controller(Process *process)
    : Base(process),
    m_proxy(nullptr)
{
}


xmrig::Controller::~Controller()
{
    delete m_proxy;
}


int xmrig::Controller::init()
{
    const int rc = Base::init();
    if (rc != 0) {
        return rc;
    }

    m_proxy = new Proxy(this);
    return 0;
}


void xmrig::Controller::start()
{
    Base::start();

    proxy()->connect();
}


void xmrig::Controller::stop()
{
    Base::stop();

    delete m_proxy;
    m_proxy = nullptr;

#   ifdef XMRIG_FEATURE_HTTP
    HttpContext::closeAll();
#   endif
}


const xmrig::StatsData &xmrig::Controller::statsData() const
{
    return proxy()->statsData();
}


const std::vector<xmrig::Worker> &xmrig::Controller::workers() const
{
    return proxy()->workers();
}


xmrig::Proxy *xmrig::Controller::proxy() const
{
    return m_proxy;
}


std::vector<xmrig::Miner*> xmrig::Controller::miners() const
{
    return proxy()->miners();
}


void xmrig::Controller::execCommand(char command)
{
    switch (command) {
#   ifdef APP_DEVEL
    case 's':
    case 'S':
        proxy()->printState();
        break;
#   endif

    case 'v':
    case 'V':
        config()->toggleVerbose();
        LOG_NOTICE("%s " WHITE_BOLD("verbose: ") CYAN_BOLD("%d"), Tags::config(), config()->isVerbose());
        break;

    case 'h':
    case 'H':
        proxy()->printHashrate();
        break;

    case 'c':
    case 'C':
        proxy()->printConnections();
        break;

    case 'd':
    case 'D':
        proxy()->toggleDebug();
        break;

    case 'w':
    case 'W':
        proxy()->printWorkers();
        break;

    default:
        break;
    }
}
