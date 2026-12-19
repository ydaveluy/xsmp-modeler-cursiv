#pragma once

#include <xsmp/validation/DeploymentValidator.hpp>

namespace xsmp {

// Checks of the schedule language (`.xsmpsed`), on top of the shared ones.
class XsmpsedValidator final : public DeploymentValidator {
 public:
  void checkSchedule(const Schedule& node,
                     cursiv::ValidationAcceptor& accept) const;

  void checkTask(const Task& node, cursiv::ValidationAcceptor& accept) const;

  void checkMissionEvent(const MissionEvent& node,
                         cursiv::ValidationAcceptor& accept) const;

  void checkSimulationEvent(const SimulationEvent& node,
                            cursiv::ValidationAcceptor& accept) const;

  void checkEpochEvent(const EpochEvent& node,
                       cursiv::ValidationAcceptor& accept) const;

  void checkZuluEvent(const ZuluEvent& node,
                      cursiv::ValidationAcceptor& accept) const;

  void checkGlobalEventTriggeredEvent(const GlobalEventTriggeredEvent& node,
                                      cursiv::ValidationAcceptor& accept) const;

  void checkCallOperation(const CallOperation& node,
                          cursiv::ValidationAcceptor& accept) const;

  void checkSetProperty(const SetProperty& node,
                        cursiv::ValidationAcceptor& accept) const;

  void checkExecuteTask(const ExecuteTask& node,
                        cursiv::ValidationAcceptor& accept) const;

  void checkTransfer(const Transfer& node,
                     cursiv::ValidationAcceptor& accept) const;
};

template <typename Services>
void registerXsmpsedValidationChecks(Services& services) {
  cursiv::ValidationRegistry& registry = *services.validationRegistry;
  const auto& validator = *services.validator;
  registry.registerChecks<
      &XsmpsedValidator::checkPath, &XsmpsedValidator::checkIntValue,
      &XsmpsedValidator::checkFloatValue, &XsmpsedValidator::checkChar8Value,
      &XsmpsedValidator::checkInt32Parameter,
      &XsmpsedValidator::checkStringParameter, &XsmpsedValidator::checkSchedule,
      &XsmpsedValidator::checkTask, &XsmpsedValidator::checkMissionEvent,
      &XsmpsedValidator::checkSimulationEvent,
      &XsmpsedValidator::checkEpochEvent, &XsmpsedValidator::checkZuluEvent,
      &XsmpsedValidator::checkGlobalEventTriggeredEvent,
      &XsmpsedValidator::checkCallOperation,
      &XsmpsedValidator::checkSetProperty, &XsmpsedValidator::checkExecuteTask,
      &XsmpsedValidator::checkTransfer>(validator);
}

}  // namespace xsmp
