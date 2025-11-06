/*
    This file is part of Rose-server.

    Rose-server is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

    Rose-server is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along with Rose-server. If not, see <https://www.gnu.org/licenses/>.
*/
#include <iostream>
#include <pistache/endpoint.h>
#include <pistache/router.h>

#define Options Http::Endpoint::Options

// Maybe implement a whitelist for IPs, if (ip is in authorized_ips) then respond
int main()
{
    using namespace Pistache;
    using namespace Rest;
    char *port = std::getenv("PORT");
    if (port == NULL)
    {
        std::cout << "The environment is not defined.\n";
        return 1;
    }

    const Address addr{Ipv4::loopback(), Port((int)port)};

    Options options = Pistache::Http::Endpoint::options().threads(1);

    Router router;

    Rest::Routes::Get(router, "/hello", );

    Http::Endpoint server{addr};
    server.init(options);
    server.setHandler(router.handler());
    server.serve();

    return 0;
}
