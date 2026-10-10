#include "hook.h"

namespace hooks
{

	bool IsInDialogueWithPlayer(const RE::Actor *a_actor, float a_comparison_value)
	{
		static RE::TESConditionItem cond;
		static std::once_flag flag;
		std::call_once(flag, [&]()
					   {
        cond.data.functionData.function = RE::FUNCTION_DATA::FunctionID::kIsInDialogueWithPlayer;
        cond.data.flags.opCode          = RE::CONDITION_ITEM_DATA::OpCode::kEqualTo;
		cond.data.object                = RE::CONDITIONITEMOBJECT::kSelf;
        cond.data.comparisonValue.f     = a_comparison_value; });

		RE::ConditionCheckParams params(const_cast<RE::TESObjectREFR *>(a_actor->As<RE::TESObjectREFR>()), nullptr);
		return cond(params);
	}

	bool OnMeleeHitHook::GetBoolVariable(RE::Actor *a_actor, std::string a_string)
	{
		auto result = false;
		a_actor->GetGraphVariableBool(a_string, result);
		return result;
	}

	int OnMeleeHitHook::GetIntVariable(RE::Actor *a_actor, std::string a_string)
	{
		auto result = 0;
		a_actor->GetGraphVariableInt(a_string, result);
		return result;
	}

	float OnMeleeHitHook::GetFloatVariable(RE::Actor *a_actor, std::string a_string)
	{
		auto result = 0.0f;
		a_actor->GetGraphVariableFloat(a_string, result);
		return result;
	}


	class OurEventSink :
		public RE::BSTEventSink<RE::TESSwitchRaceCompleteEvent>,
		public RE::BSTEventSink<RE::TESEquipEvent>,
		public RE::BSTEventSink<RE::TESCombatEvent>,
		public RE::BSTEventSink<RE::TESActorLocationChangeEvent>,
		public RE::BSTEventSink<RE::TESSpellCastEvent>,
		public RE::BSTEventSink<RE::TESDeathEvent>,
		public RE::BSTEventSink<SKSE::ModCallbackEvent>
	{
		OurEventSink() = default;
		OurEventSink(const OurEventSink&) = delete;
		OurEventSink(OurEventSink&&) = delete;
		OurEventSink& operator=(const OurEventSink&) = delete;
		OurEventSink& operator=(OurEventSink&&) = delete;

	public:
		static OurEventSink* GetSingleton()
		{
			static OurEventSink singleton;
			return &singleton;
		}

		RE::BSEventNotifyControl ProcessEvent(const RE::TESSwitchRaceCompleteEvent* event, RE::BSTEventSource<RE::TESSwitchRaceCompleteEvent>*)
		{
			auto a_actor = event->subject->As<RE::Actor>();

			if (!a_actor) {
				return RE::BSEventNotifyControl::kContinue;
			}

			return RE::BSEventNotifyControl::kContinue;
		}

		RE::BSEventNotifyControl ProcessEvent(const RE::TESDeathEvent *event, RE::BSTEventSource<RE::TESDeathEvent> *)
		{
			auto a_actor = event->actorDying->As<RE::Actor>();

			if (!a_actor)
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			if (a_actor->IsPlayerRef()){
				
			}else{
				
			}

			return RE::BSEventNotifyControl::kContinue;
		}

		RE::BSEventNotifyControl ProcessEvent(const RE::TESEquipEvent* event, RE::BSTEventSource<RE::TESEquipEvent>*){

			if (!event || !event->actor)
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			const auto a_actor = event->actor->As<RE::Actor>();

			if (!a_actor || !a_actor->Is(RE::FormType::ActorCharacter) || a_actor->IsPlayerRef())
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			if(IsInDialogueWithPlayer(a_actor, 1.0f))
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			if (!OnMeleeHitHook::GetBoolVariable(a_actor, "bNSGR_IsRecharging"))
			{
				a_actor->SetGraphVariableBool("bNSGR_IsRecharging", true);

				OnMeleeHitHook::GetSingleton()->Scan_Inv(a_actor);

				a_actor->SetGraphVariableBool("bNSGR_IsRecharging", false);
			}

			return RE::BSEventNotifyControl::kContinue;
		}

		RE::BSEventNotifyControl ProcessEvent(const SKSE::ModCallbackEvent* event, RE::BSTEventSource<SKSE::ModCallbackEvent>*)
		{
			if (!event || event->eventName.empty())
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			if (event->eventName == "CustomYEvent")
			{
				logger::info("Custom Event Recieved");

				// Settings::GetSingleton()->Load();
			}


			return RE::BSEventNotifyControl::kContinue;
		}

		RE::BSEventNotifyControl ProcessEvent(const RE::TESCombatEvent* event, RE::BSTEventSource<RE::TESCombatEvent>*){

			if (!event || !event->actor)
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			const auto a_actor = event->actor->As<RE::Actor>();

			if (!a_actor || !a_actor->Is(RE::FormType::ActorCharacter) || a_actor->IsPlayerRef())
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			switch (event->newState.get())
			{
			case RE::ACTOR_COMBAT_STATE::kCombat:
			case RE::ACTOR_COMBAT_STATE::kSearching:
			case RE::ACTOR_COMBAT_STATE::kNone:

				if (!OnMeleeHitHook::GetBoolVariable(a_actor, "bNSGR_IsRecharging"))
				{
					a_actor->SetGraphVariableBool("bNSGR_IsRecharging", true);

					OnMeleeHitHook::GetSingleton()->Scan_Inv(a_actor);

					a_actor->SetGraphVariableBool("bNSGR_IsRecharging", false);
				}
				break;

			default:
				break;
			}

			return RE::BSEventNotifyControl::kContinue;
		}

		RE::BSEventNotifyControl ProcessEvent(const RE::TESActorLocationChangeEvent* event, RE::BSTEventSource<RE::TESActorLocationChangeEvent>*)
		{
			auto a_actor = event->actor->As<RE::Actor>();

			if (!a_actor || !a_actor->IsPlayerRef()) {
				return RE::BSEventNotifyControl::kContinue;
			}


			return RE::BSEventNotifyControl::kContinue;
		}

		RE::BSEventNotifyControl ProcessEvent(const RE::TESSpellCastEvent* event, RE::BSTEventSource<RE::TESSpellCastEvent>*)
		{
			if (!event || !event->object)
			{
				return RE::BSEventNotifyControl::kContinue;
			}
			auto a_actor = event->object->As<RE::Actor>();

			if (!a_actor)
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			if (!OnMeleeHitHook::GetBoolVariable(a_actor, "dya"))
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			auto eSpell = RE::TESForm::LookupByID(event->spell);

			if (eSpell && eSpell->Is(RE::FormType::Spell)) {
				auto rSpell = eSpell->As<RE::SpellItem>();
				switch (rSpell->GetSpellType()) {
				case RE::MagicSystem::SpellType::kSpell:

					break;

				default:
					break;
				}
			}
			return RE::BSEventNotifyControl::kContinue;
		}
	};

	bool OnMeleeHitHook::RechargeWeaponfunc(RE::Actor *actor, RE::TESBoundObject *object, RE::ExtraDataList *extra)
	{
		bool recharged = false;

		float maxCharge = 0.0f;

		bool wornLeft = extra->HasType(RE::ExtraDataType::kWornLeft);
		bool wornRight = !wornLeft && extra->HasType(RE::ExtraDataType::kWorn);

		if (const auto ench = object->As<RE::TESEnchantableForm>(); ench && ench->formEnchanting)
		{
			maxCharge = (float)ench->amountofEnchantment;

		}else if (const RE::ExtraEnchantment *extraEnchant = static_cast<RE::ExtraEnchantment *>(extra->GetByType(RE::ExtraDataType::kEnchantment)); extraEnchant)
		{
			maxCharge = (float)extraEnchant->charge;
		}

		if (maxCharge > 0.0f)
		{
			// actor->RefreshEquippedActorValueCharge(object, extra, wornLeft);

			if (wornLeft || wornRight)
			{
				RE::ActorValue actorValue = wornLeft ? RE::ActorValue::kLeftItemCharge : RE::ActorValue::kRightItemCharge;

				const auto itemCharge = actor->AsActorValueOwner()->GetActorValue(actorValue);

				if (itemCharge < maxCharge)
				{
					const auto SoulGemList = GetSoulgemList(actor);

					if (!SoulGemList.empty())
					{
						const auto initial_diff = maxCharge - itemCharge;
						std::vector<std::pair<RE::TESSoulGem *, float>> used_gems;
						auto accumCharge = 0.0f;

						for (const auto &gem : SoulGemList)
						{
							if (gem.first)
							{
								const auto soulcharge = GetCharges(gem.second);
								if ((soulcharge > initial_diff) && ((soulcharge - initial_diff) / soulcharge) > 0.1)
								{
									continue;
								}
								else
								{
									accumCharge += soulcharge;
									used_gems.emplace_back(std::make_pair(gem.first, soulcharge));
								}
							}

							if (accumCharge >= initial_diff)
							{
								break;
							}
						}

						if (!used_gems.empty())
						{
							logger::info("attempting to recharge {} for {}. current charge: {:.2f} / {:.2f}"sv, object->GetName(), actor->GetName(), itemCharge, maxCharge);

							const auto bonus = actor->HasPerk(RE::TESDataHandler::GetSingleton()->LookupForm<RE::BGSPerk>(0x58F7C, "Skyrim.esm")) ? 250.0f : 0.0f;

							const auto r_points = accumCharge + bonus;

							actor->AsActorValueOwner()->ModActorValue(RE::ACTOR_VALUE_MODIFIER::kDamage, actorValue, r_points);

							const auto newCharge = actor->AsActorValueOwner()->GetActorValue(actorValue);

							actor->RefreshEquippedActorValueCharge(object, extra, wornLeft);

							if (newCharge > itemCharge)
							{
								if ((newCharge - itemCharge) >= r_points)
								{
									for (const auto &u_gem : used_gems)
									{
										if (u_gem.first)
										{
											if (!u_gem.first->HasKeywordString("ReusableSoulGem"))
											{
												actor->RemoveItem(u_gem.first, 1, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr);
											}
											else
											{
												u_gem.first->currentSoul = RE::SOUL_LEVEL::kNone;
											}

											logger::info("weapon: {} gem-used: {} contained-points: {}"sv, object->GetName(), u_gem.first->GetName(), u_gem.second);
										}
									}

									recharged = true;
									logger::info("weapon: {} total recharged-points: {} final charge: {:.2f} / {:.2f}"sv, object->GetName(), r_points, newCharge, maxCharge);
								}
							}
						}
					}
				}
			}
		}

		return recharged;
	}

	std::vector<std::pair<RE::TESSoulGem *, RE::SOUL_LEVEL>> OnMeleeHitHook::GetSoulgemList(RE::Actor *a_actor)
	{
		auto inv = a_actor->GetInventory();
		std::vector<std::pair<RE::TESSoulGem *, RE::SOUL_LEVEL>> SoulGemList;
		for (auto &[item, data] : inv)
		{
			const auto &[count, entry] = data;
			if (count > 0 && entry->object && entry->object->Is(RE::FormType::SoulGem))
			{
				if (entry->GetSoulLevel() > RE::SOUL_LEVEL::kNone)
				{
					SoulGemList.emplace_back(std::make_pair(entry->object->As<RE::TESSoulGem>(), entry->GetSoulLevel()));
				}
			}
			continue;
		}

		return SoulGemList;
	}

	float OnMeleeHitHook::GetCharges(RE::SOUL_LEVEL a_soul)
	{
		float charge = 0.0f;

		switch (a_soul)
		{
		case RE::SOUL_LEVEL::kPetty:
			charge = 250.0f;
			break;

		case RE::SOUL_LEVEL::kLesser:
			charge = 500.0f;
			break;

		case RE::SOUL_LEVEL::kCommon:
			charge = 1000.0f;
			break;

		case RE::SOUL_LEVEL::kGreater:
			charge = 2000.0f;
			break;

		case RE::SOUL_LEVEL::kGrand:
			charge = 3000.0f;
			break;

		default:
			break;
		}

		return charge;
	}

	std::pair<RE::TESSoulGem *, float> OnMeleeHitHook::GetSoulgem(RE::Actor *a_actor, float initial_diff)
	{

		auto SoulGemList = GetSoulgemList(a_actor);

		if (!SoulGemList.empty())
		{
			for (const auto &gem : SoulGemList)
			{
				if(gem.first)
				{
					auto soulcharge = GetCharges(gem.second);
					if ((soulcharge > initial_diff) && ((soulcharge - initial_diff) / soulcharge) > 0.1)
					{
						continue;
					}
					else
					{
						return {gem.first, soulcharge};
					}
				}
			}
		}
		return {nullptr, 0.0f};
	}

	void OnMeleeHitHook::Scan_Inv(RE::Actor *a_actor)
	{
		const auto inv = a_actor->GetInventory();

		for (const auto &[item, data] : inv)
		{
			const auto &[count, entry] = data;

			if (count > 0 && entry->object && entry->object->formType && entry->object->formType == RE::FormType::Weapon && entry->IsEnchanted())
			{
				if (entry->extraLists)
				{
					for (const auto &j : *entry->extraLists)
					{
						if (j && entry->IsWorn())
						{
							if (GetSingleton()->RechargeWeaponfunc(a_actor, entry->object, j))
							{
								break;
							}
						}
					}
				}
			}
		}
	}
	

	RE::BSEventNotifyControl animEventHandler::HookedProcessEvent(RE::BSAnimationGraphEvent& a_event, RE::BSTEventSource<RE::BSAnimationGraphEvent>* src)
	{
		FnProcessEvent fn = fnHash.at(*(uint64_t*)this);

		if (!a_event.holder) {
			return fn ? (this->*fn)(a_event, src) : RE::BSEventNotifyControl::kContinue;
		}

		RE::Actor* actor = const_cast<RE::TESObjectREFR*>(a_event.holder)->As<RE::Actor>();
		switch (hash(a_event.tag.c_str(), a_event.tag.size())) {
		case "BeginCastLeft"_h:
		    
			break;

		default:
			break;
		}

		return fn ? (this->*fn)(a_event, src) : RE::BSEventNotifyControl::kContinue;
	}

	std::unordered_map<uint64_t, animEventHandler::FnProcessEvent> animEventHandler::fnHash;

	void OnMeleeHitHook::install(){

		auto eventSink = OurEventSink::GetSingleton();

		// ScriptSource
		auto* eventSourceHolder = RE::ScriptEventSourceHolder::GetSingleton();
		// eventSourceHolder->AddEventSink<RE::TESSwitchRaceCompleteEvent>(eventSink);
		eventSourceHolder->AddEventSink<RE::TESEquipEvent>(eventSink);
		eventSourceHolder->AddEventSink<RE::TESCombatEvent>(eventSink);
		//eventSourceHolder->AddEventSink<RE::TESActorLocationChangeEvent>(eventSink);
		//eventSourceHolder->AddEventSink<RE::TESSpellCastEvent>(eventSink);
		//eventSourceHolder->AddEventSink<RE::TESDeathEvent>(eventSink);
	}


	void OnMeleeHitHook::install_pluginListener(){
		auto eventSink = OurEventSink::GetSingleton();
		SKSE::GetModCallbackEventSource()->AddEventSink(eventSink);
	}

	bool OnMeleeHitHook::BindPapyrusFunctions(VM* vm)
	{
		//vm->RegisterFunction("XXXX", "XXXXX", XXXX);
		return true;
	}

	int OnMeleeHitHook::GenerateRandomInt(int value_a, int value_b)
	{
		std::mt19937 generator(rd());
		std::uniform_int_distribution<int> dist(value_a, value_b);
		return dist(generator);
	}

	float OnMeleeHitHook::GenerateRandomFloat(float value_a, float value_b)
	{
		std::mt19937 generator(rd());
		std::uniform_real_distribution<float> dist(value_a, value_b);
		return dist(generator);
	}
	double OnMeleeHitHook::GenerateRandomDouble(double value_a, double value_b)
	{
		std::mt19937 generator(rd());
		std::uniform_real_distribution<double> dist(value_a, value_b);
		return dist(generator);
	}

	void OnMeleeHitHook::RegisterforUpdate(RE::Actor *a_actor, std::tuple<RE::MagicCaster *, std::chrono::steady_clock::time_point, std::chrono::milliseconds, std::string> data)
	{
		auto itt = _Timer.find(a_actor);
		if (itt == _Timer.end())
		{
			std::vector<std::tuple<RE::MagicCaster *, std::chrono::steady_clock::time_point, std::chrono::milliseconds, std::string>> Hen;
			Hen.emplace_back(data);
			_Timer.emplace(a_actor, Hen);
		}
		else
		{
			itt->second.emplace_back(data);
		}
	}


	void OnMeleeHitHook::Update(RE::Actor* a_actor, [[maybe_unused]] float a_delta)
	{
		if (a_actor->GetActorRuntimeData().currentProcess && a_actor->GetActorRuntimeData().currentProcess->InHighProcess() && a_actor->Is3DLoaded()){
			// if (GetBoolVariable(a_actor, ""))
			// {	
			// }
			// GetSingleton()->Process_Updates(a_actor, std::chrono::steady_clock::now());
		}
	}

	void OnMeleeHitHook::Process_Updates(RE::Actor *a_actor, std::chrono::steady_clock::time_point time_now)
	{
		if (!a_actor)
		{
			return;
		}

		const auto &it = _Timer.find(a_actor);

		if (it != _Timer.end())
		{
			if (!it->second.empty())
			{
				for (auto data : it->second)
				{
					RE::MagicCaster *caster = nullptr;
					std::chrono::steady_clock::time_point time_initial;
					std::chrono::milliseconds time_required;
					std::string function;
					std::tie(caster, time_initial, time_required, function) = data;

					if (duration_cast<std::chrono::milliseconds>(time_now - time_initial).count() >= time_required.count())
					{
						auto H = RE::TESDataHandler::GetSingleton();
						switch (hash(function.c_str(), function.size()))
						{
						case "Dummy_Update"_h:

							break;

						default:
							break;
						}
						std::vector<std::tuple<RE::MagicCaster *, std::chrono::steady_clock::time_point, std::chrono::milliseconds, std::string>>::iterator position = std::find(it->second.begin(), it->second.end(), data);
						if (position != it->second.end())
						{
							it->second.erase(position);
						}
					}
				}
			}
			else
			{
				_Timer.erase(it);
			}
		}
	}


}

// if (wornLeft || wornRight)
// {
// 	RE::ActorValue actorValue = wornLeft ? RE::ActorValue::kLeftItemCharge : RE::ActorValue::kRightItemCharge;

// 	float itemCharge = actor->AsActorValueOwner()->GetActorValue(actorValue);

// 	if (itemCharge < maxCharge)
// 	{
// 		auto ud = GetSingleton()->GetSoulgem(actor, maxCharge - itemCharge);
// 		if (ud.first)
// 		{
// 			logger::info("attempting to recharge weapon {} for actor {}", object->GetName(), actor->GetName());

// 			auto r_points = ud.second + bonus;

// 			logger::info("current charge: {:.2f} / {:.2f}", itemCharge, maxCharge);

// 			actor->AsActorValueOwner()->ModActorValue(actorValue, r_points);

// 			auto newCharge = actor->AsActorValueOwner()->GetActorValue(actorValue);

// 			if (newCharge > itemCharge)
// 			{
// 				if ((newCharge - itemCharge) >= r_points)
// 				{
// 					if (!ud.first->HasKeywordString("ReusableSoulGem"))
// 					{
// 						actor->RemoveItem(ud.first, 1, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr);
// 					}
// 					else
// 					{

// 						ud.first->currentSoul = RE::SOUL_LEVEL::kNone;
// 					}

// 					recharged = true;
// 					logger::info("name {} recharged-points {} gem-used {} final charge {:.2f} / {:.2f}", object->GetName(), r_points, ud.first->GetName(), newCharge, maxCharge);
// 				}
// 			}
// 		}
// 	}
// }

// bool wornLeft = extra->HasType(RE::ExtraDataType::kWornLeft);
// bool wornRight = !wornLeft && extra->HasType(RE::ExtraDataType::kWorn);

// auto item = RE::TESForm::LookupByID<RE::TESBoundObject>(event->baseObject);

// if (!item)
// {
// 	return RE::BSEventNotifyControl::kContinue;
// }

// if (item->IsWeapon())
// {

// }

// if (auto Charge = extra->GetByType<RE::ExtraCharge>(); Charge)
// {
// 	const auto itemCharge = Charge->charge;

// 	if (itemCharge < maxCharge)
// 	{
// 		const auto SoulGemList = GetSoulgemList(actor);

// 		if (!SoulGemList.empty())
// 		{
// 			const auto initial_diff = maxCharge - itemCharge;
// 			std::vector<std::pair<RE::TESSoulGem *, float>> used_gems;
// 			auto accumCharge = 0.0f;

// 			for (const auto &gem : SoulGemList)
// 			{
// 				if (gem.first)
// 				{
// 					const auto soulcharge = GetCharges(gem.second);
// 					if ((soulcharge > initial_diff) && ((soulcharge - initial_diff) / soulcharge) > 0.1)
// 					{
// 						continue;
// 					}
// 					else
// 					{
// 						accumCharge += soulcharge;
// 						used_gems.emplace_back(std::make_pair(gem.first, soulcharge));
// 					}
// 				}

// 				if (accumCharge >= initial_diff)
// 				{
// 					break;
// 				}
// 			}

// 			if (!used_gems.empty())
// 			{
// 				logger::info("attempting to recharge {} for {}. current charge: {:.2f} / {:.2f}"sv, object->GetName(), actor->GetName(), itemCharge, maxCharge);

// 				const auto bonus = actor->HasPerk(RE::TESDataHandler::GetSingleton()->LookupForm<RE::BGSPerk>(0x58F7C, "Skyrim.esm")) ? 250.0f : 0.0f;

// 				const auto r_points = accumCharge + bonus;

// 				Charge->charge = itemCharge + r_points;

// 				const auto newCharge = Charge->charge;

// 				actor->RefreshEquippedActorValueCharge(object, extra, wornLeft);

// 				if (newCharge > itemCharge)
// 				{
// 					if ((newCharge - itemCharge) >= r_points)
// 					{
// 						for (const auto &u_gem : used_gems)
// 						{
// 							if (u_gem.first)
// 							{
// 								if (!u_gem.first->HasKeywordString("ReusableSoulGem"))
// 								{
// 									actor->RemoveItem(u_gem.first, 1, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr);
// 								}
// 								else
// 								{
// 									u_gem.first->currentSoul = RE::SOUL_LEVEL::kNone;
// 								}

// 								logger::info("weapon: {} gem-used: {} contained-points: {}"sv, object->GetName(), u_gem.first->GetName(), u_gem.second);
// 							}
// 						}

// 						recharged = true;
// 						logger::info("weapon: {} total recharged-points: {} final charge: {:.2f} / {:.2f}"sv, object->GetName(), r_points, newCharge, maxCharge);
// 					}
// 				}
// 			}
// 		}
// 	}
// }