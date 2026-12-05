#include "qt_network_provider.h"

void QtNetworkProvider::get_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    getShared(url, headers, on_response, on_failure);
}

void QtNetworkProvider::post_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    postShared(url, headers, on_response, on_failure);
}

void QtNetworkProvider::post_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const nlohmann::json& body, const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    postShared(url, headers, body, on_response, on_failure);
}

void QtNetworkProvider::put_file_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const std::string& file_path, const nlohmann::json& task_info,
    const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    putFileShared(url, headers, file_path, task_info, on_response, on_failure);
}

void QtNetworkProvider::download_file_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const std::string& file_path, const nlohmann::json& task_info,
    const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    downloadFileShared(url, headers, file_path, task_info, on_response, on_failure);
}

void QtNetworkProvider::patch_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const nlohmann::json& body, const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    patchShared(url, headers, body, on_response, on_failure);
}

void QtNetworkProvider::put_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const nlohmann::json& body, const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    putShared(url, headers, body, on_response, on_failure);
}

void QtNetworkProvider::destroy_impl(const std::string& url, const std::map<std::string, std::string>& headers,
    const std::function<void(const amqhi::HttpResponse& response)>& on_response,
    const std::function<void(std::int16_t error_code, const std::string& data)>& on_failure)
{
    destroyShared(url, headers, on_response, on_failure);
}
