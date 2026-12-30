#include "linux_secure_storage_provider.h"

bool LinuxSecureStorageProvider::set_secure_string(const std::string_view& key, const std::string& value)
{
#ifdef NDEBUG
    return set_secure_string_shared("com.amqhi.Cloud", "Amqhi Cloud " + std::string(key), key, value);
#else
    return set_secure_string_shared("com.amqhi.Cloud.Debug", "Amqhi Cloud Debug " + std::string(key), key, value);
#endif
}

std::string LinuxSecureStorageProvider::get_secure_string(const std::string_view& key, const std::string& default_value)
{
#ifdef NDEBUG
    return get_secure_string_shared("com.amqhi.Cloud", key, default_value);
#else
    return get_secure_string_shared("com.amqhi.Cloud.Debug", key, default_value);
#endif
}

void LinuxSecureStorageProvider::remove_secure_string(const std::string_view& key)
{
#ifdef NDEBUG
    remove_secure_string_shared("com.amqhi.Cloud", key);
#else
    remove_secure_string_shared("com.amqhi.Cloud.Debug", key);
#endif
}

