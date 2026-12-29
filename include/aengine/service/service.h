#pragma once

namespace aengine::service {

class ServiceHost;

class Service {
public:
  virtual ~Service() = default;

  virtual bool initialize(ServiceHost &host) { return true; }

  virtual void shutdown() {}
};

} // namespace aengine::service
