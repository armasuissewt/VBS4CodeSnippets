#pragma once

#include <APIHelper.h>
#include <cassert>
#include <string>

#include <ComponentAPI.h>
#include <ApplicationListenerAPI.h>
#include <MissionAPI.h>
#include <ScriptAPI.h>
#include <MissionEditorAPI.h>
#include <TransformationAspectAPI.h>
#include <WorldAPI.h>
#include <OSServiceAPI.h>
#include <OSWindowAPI.h>
#include <ScreenDrawAPI.h>

class Gears : public APIHelper<Gears, APIManager_v6>
{
  friend class APIHelper<Gears, APIManager_v6>;

public:
  START_APIS(Gears)
  REGISTER_API(MissionAPI, 9, Single)
  REGISTER_API(ScriptAPI, 3, Single)
  REGISTER_API(MissionEditorAPI, 3, Single)
  REGISTER_API(TransformationAspectAPI, 8, Single)
  REGISTER_API(WorldAPI, 10, Single)
  REGISTER_API(OSServiceAPI, 9, Single)
  REGISTER_API(OSWindowAPI, 5, Instance)
  REGISTER_API(ScreenDrawAPI, 1, Single)
  END_APIS()

  START_MY_APIS(Gears)
  REGISTER_MY_API(ComponentAPI, 6)
  REGISTER_MY_API(ApplicationListenerAPI, 2)
  END_MY_APIS()

private:
  static void OnInitializeAPIs()
  {
    // Any additional API processing needed after APIs have loaded can happen here.
    // Example: You requested All of an API, but only want at most X of them. Use this function to remove the unwanted ones from the vector.
  }

  static void OnReleaseAPIs()
  {
    // This is the last chance to access the APIs.
    // Instanced APIs are Free'd and all APIs are set to nullptr after this function is called.
  }

  static void OnRequestError(const std::string& api_name, int32_t version, APIAllocation allocation, const std::string& message)
  {
    // One of the APIs requested wasn't found. Some common reasons include:
    //   1) No components in the Application Directory implement the requested API.
    //   2) A component that implements the requested API is present but is not successfully loading. Check ComponentLoadStatus.log for more details.
    //   3) A component that implements the requested API is present but it implements a different version of the API.

  }

  // Disabled to prevent creation and copying of this object
  Gears() { }
  Gears(const Gears&) { }
  Gears& operator=(const Gears&) { return *this; }
};
