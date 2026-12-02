#include <httplib.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

using nlohmann::json;

struct AcademicProfile {
    std::string department;
    double cgpa;
};

bool isEligible(const AcademicProfile& student, const AcademicProfile& drive) {
    const bool departmentMatches = drive.department == "All departments" ||
                                   drive.department == student.department;
    return departmentMatches && student.cgpa >= drive.cgpa;
}

AcademicProfile readProfile(const json& data) {
    const auto department = data.at("dept").get<std::string>();
    const auto cgpa = data.at("cgpa").get<double>();
    if (department.empty() || !std::isfinite(cgpa) || cgpa < 0 || cgpa > 10) {
        throw std::invalid_argument("Department must be set and CGPA must be between 0 and 10.");
    }
    return {department, cgpa};
}

void sendJson(httplib::Response& response, int status, const json& data) {
    response.status = status;
    response.set_content(data.dump(), "application/json");
}

void checkEligibility(const httplib::Request& request, httplib::Response& response) {
    try {
        const auto payload = json::parse(request.body);
        const auto drive = readProfile(payload.at("drive"));
        const auto& students = payload.at("students");
        if (!students.is_array()) {
            throw std::invalid_argument("Students must be an array.");
        }

        auto eligibleIds = json::array();
        for (const auto& entry : students) {
            const auto id = entry.at("id").get<std::string>();
            const auto student = readProfile(entry);
            if (isEligible(student, drive)) {
                eligibleIds.push_back(id);
            }
        }
        sendJson(response, 200, {{"eligibleIds", eligibleIds}});
    } catch (const json::exception&) {
        sendJson(response, 400, {{"error", "Send a drive and a list of students with valid fields."}});
    } catch (const std::invalid_argument& error) {
        sendJson(response, 400, {{"error", error.what()}});
    }
}

int main(int argc, char* argv[]) {
    const std::string webRoot = argc > 1 ? argv[1] : "dist";
    httplib::Server server;
    if (!std::filesystem::is_regular_file(std::filesystem::path(webRoot) / "index.html") ||
        !server.set_mount_point("/", webRoot)) {
        std::cerr << "Website files not found. Start PlacePro from the project folder containing dist.\n";
        return 1;
    }

    server.set_payload_max_length(1024 * 1024);
    server.Post("/api/eligibility", checkEligibility);

    constexpr char host[] = "127.0.0.1";
    constexpr int port = 8080;
    if (!server.bind_to_port(host, port)) {
        std::cerr << "Could not bind port 8080. Stop any existing local server and try again.\n";
        return 1;
    }

    std::cout << "PlacePro is running at http://127.0.0.1:8080\n" << std::flush;
    return server.listen_after_bind() ? 0 : 1;
}
