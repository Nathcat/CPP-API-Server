/**
 * @file api.hpp
 * @brief Declares API functions and wrapper classes around a CPP HTTP library
 */

#ifndef _API
#define _API

#include <httplib.h>
#include <string>
#include <vector>

namespace nathcat {
namespace api {
namespace util {
/**
 * @brief Read the contents of a file into a string
 */
std::string read_file(std::string);
} // namespace util

typedef void (*HandlerFunc)(const httplib::Request &, httplib::Response &);

/**
 * @class methodhandlers
 * @brief Contains a set of handlers for different HTTP methods.
 *
 */
struct methodhandlers {
  HandlerFunc get;
  HandlerFunc post;
};

/**
 * @class endpoint
 * @brief Represents a server endpoint
 *
 */
struct endpoint {
  /**
   * @brief The path at which the endpoint is accessible
   */
  std::string path;
  /**
   * @brief The handlers for this endpoint
   */
  struct methodhandlers handlers;
};

/**
 * @class Server
 * @brief Encapsulates an internal HTTP server with some QoL methods
 *
 */
class Server {
private:
  httplib::Server http;

public:
  Server();

  /**
   * @brief Register a new endpoint to the server
   */
  void registerEndpoint(struct endpoint);

  /**
   * @brief Register a set of endpoints
   */
  void registerEndpoints(std::vector<struct endpoint>);

  /**
   * @brief Starts the server listening to requests
   *
   * @param host The host IP to listen on
   * @param port The port to listen on
   */
  bool listen(std::string host, int port) { return http.listen(host, port); }
};

/**
 * @brief Attempt to extract a cookie from a request
 *
 * @param req The request
 * @param name The cookie name to look for
 * @return the string value of the cookie, "" if the cookie cannot be found
 */
std::string get_cookie(const httplib::Request &req, std::string name);
} // namespace api
} // namespace nathcat

#endif
