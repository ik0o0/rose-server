/*
    This file is part of Rose-server.

    Rose-server is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

    Rose-server is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along with Rose-server. If not, see <https://www.gnu.org/licenses/>.
*/
#include <iostream>
#include <crow.h>

// Maybe implement a whitelist for IPs, if (ip is in authorized_ips) then respond
int main()
{
    char *port{std::getenv("PORT")};
    if (port == NULL)
    {
        std::cout << "The environnement is not defined.\n";
        return 1;
    }

    crow::SimpleApp app;

    CROW_ROUTE(app, "/hello/<int>")
    ([](int id){
        crow::json::wvalue body{{"message", "Hello Crow!"}};
        body["test"] = id;
        return body;
    });

    app
        .port(8080)
        .run();

    return 0;
}
