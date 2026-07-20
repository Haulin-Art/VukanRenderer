#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

#include <iostream>
#include <vector>
#include <stdexcept>

int main()
{
    // ── 1. Initialise GLFW ──────────────────────────────────────────
    if (!glfwInit())
    {
        std::cerr << "ERROR: glfwInit() failed" << std::endl;
        return -1;
    }
    std::cout << "[OK] GLFW initialised" << std::endl;

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);   // no OpenGL context
    GLFWwindow* window = glfwCreateWindow(800, 600, "Vulkan Test", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "ERROR: glfwCreateWindow() failed" << std::endl;
        glfwTerminate();
        return -1;
    }
    std::cout << "[OK] GLFW window created" << std::endl;

    // ── 2. Get required instance extensions from GLFW ──────────────
    uint32_t glfwExtCount = 0;
    const char** glfwExts = glfwGetRequiredInstanceExtensions(&glfwExtCount);
    std::vector<const char*> extensions(glfwExts, glfwExts + glfwExtCount);
    std::cout << "[OK] GLFW requires " << glfwExtCount << " instance extension(s):" << std::endl;
    for (uint32_t i = 0; i < glfwExtCount; ++i)
        std::cout << "      " << glfwExts[i] << std::endl;

    // ── 3. Create Vulkan instance ──────────────────────────────────
    VkApplicationInfo appInfo{};
    appInfo.sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName   = "Vulkan Environment Test";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName        = "No Engine";
    appInfo.engineVersion      = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion         = VK_API_VERSION_1_3;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo        = &appInfo;
    createInfo.enabledExtensionCount   = static_cast<uint32_t>(extensions.size());
    createInfo.ppEnabledExtensionNames = extensions.data();

    VkInstance instance = VK_NULL_HANDLE;
    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);
    if (result != VK_SUCCESS)
    {
        std::cerr << "ERROR: vkCreateInstance() returned " << result << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    std::cout << "[OK] Vulkan instance created" << std::endl;

    // ── 4. Enumerate physical devices ───────────────────────────────
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    std::cout << "[OK] Found " << deviceCount << " physical device(s):" << std::endl;
    for (uint32_t i = 0; i < deviceCount; ++i)
    {
        VkPhysicalDeviceProperties props{};
        vkGetPhysicalDeviceProperties(devices[i], &props);
        std::cout << "      [" << i << "] " << props.deviceName
                  << "  (Vulkan " << VK_API_VERSION_MAJOR(props.apiVersion)
                  << "." << VK_API_VERSION_MINOR(props.apiVersion)
                  << "." << VK_API_VERSION_PATCH(props.apiVersion) << ")"
                  << std::endl;
    }

    // ── 5. Quick GLM sanity check ──────────────────────────────────
    glm::vec3 v(1.0f, 2.0f, 3.0f);
    std::cout << "[OK] GLM works — vec3("
              << v.x << ", " << v.y << ", " << v.z << "), length = "
              << glm::length(v) << std::endl;

    // ── 6. Tear-down ────────────────────────────────────────────────
    vkDestroyInstance(instance, nullptr);
    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "\n=== ALL CHECKS PASSED ===" << std::endl;
    return 0;
}
