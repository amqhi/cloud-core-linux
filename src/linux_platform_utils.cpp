#include "linux_platform_utils.h"

std::string LinuxPlatformUtils::get_device_name() const
{
    return get_device_name_shared();
}

std::string LinuxPlatformUtils::get_file_sha256_checksum(const std::string& file_path) const
{
    return get_file_sha256_checksum_shared(file_path);
}
