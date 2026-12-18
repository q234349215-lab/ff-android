// QNN compatibility seam for builds that intentionally ship NCNN only.
// No Qualcomm headers or runtime libraries are included in this translation unit.
#include "ffnn.h"
#include "ffqnn.h"

namespace {
const std::string kDisabled = "QNN backend disabled in this build";
std::string g_tier;
}

namespace ffqnn {
bool init(const std::string&, const std::string&, const std::string&) { return false; }
Handle load(const std::string&) { return nullptr; }
void release(Handle) {}
std::vector<std::string> inputNames(Handle) { return {}; }
std::vector<std::string> outputNames(Handle) { return {}; }
std::vector<std::vector<int>> inputShapes(Handle) { return {}; }
std::vector<std::vector<int>> outputShapes(Handle) { return {}; }
bool execute(Handle, const std::vector<std::string>&, const std::vector<const float*>&,
             std::vector<std::vector<float>>&) { return false; }
const char* lastError() { return kDisabled.c_str(); }
DeviceInfo deviceInfo() { return {}; }
std::vector<std::string> tierChain(const DeviceInfo&) { return {"v68"}; }
std::string pickTier(const DeviceInfo&) { return "v68"; }
Fp16 fp16Canary(const std::string&) { return Fp16::Unknown; }
}

namespace ffnn {
bool qnnInit(const InitSpec&) { return false; }
Handle qnnOpen(const std::string&) { return nullptr; }
const char* qnnLastError() { return kDisabled.c_str(); }
DeviceInfo qnnDeviceInfo() {
  DeviceInfo d;
  d.backend = Backend::Qnn;
  d.name = kDisabled;
  return d;
}
const std::vector<std::string>& qnnChain() {
  static const std::vector<std::string> empty;
  return empty;
}
bool qnnVariantPresent(const std::string&) { return false; }
void qnnUseTier(const std::string& tier) { g_tier = tier; }
const std::string& qnnTier() { return g_tier; }
}
