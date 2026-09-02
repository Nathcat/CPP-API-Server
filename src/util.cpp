#include "jdbc/cppconn/exception.h"
#include "jdbc/cppconn/prepared_statement.h"
#include "jdbc/cppconn/resultset.h"
#include <api/api.hpp>
#include <api/sql.hpp>
#include <fstream>
#include <regex>
#include <sstream>

bool nathcat::sqlwrapper::util::isMemberOfGroup(
    std::unique_ptr<sql::Connection> &db, int user, int group) {
  // Check if the user is a basic member
  std::unique_ptr<sql::PreparedStatement> stmt{db->prepareStatement(
      "select count(*) as 'count' from DataCat.Group_Members where `group` = ? "
      "and `user` = ?")};

  stmt->setInt(1, group);
  stmt->setInt(2, user);

  std::unique_ptr<sql::ResultSet> res{stmt->executeQuery()};

  int count;

  if (!res->next())
    throw sql::SQLException();

  count = res->getInt("count");
  if (count > 0)
    return true;

  // If not, check if they are the owner
  stmt = std::unique_ptr<sql::PreparedStatement>{db->prepareStatement(
      "select count(*) as 'count' from DataCat.`Groups` where "
      "`owner` = ? and `id` = ?")};

  stmt->setInt(1, user);
  stmt->setInt(2, group);

  res = std::unique_ptr<sql::ResultSet>{stmt->executeQuery()};

  if (!res->next())
    throw sql::SQLException();

  count = res->getInt("count");
  return count > 0;
}

std::string nathcat::api::get_cookie(const httplib::Request &req,
                                     std::string name) {
  if (!req.has_header("Cookie"))
    return "";

  std::string cookies = req.get_header_value("Cookie");

  std::regex r(name.append("=([^;]*);?"));

  std::smatch match;
  if (std::regex_match(cookies, match, r)) {
    return match[1].str();
  } else {
    return "";
  }
}

std::string nathcat::api::util::read_file(std::string path) {
  std::ifstream f(path);
  std::stringstream s;
  s << f.rdbuf();

  f.close();
  return s.str();
}
