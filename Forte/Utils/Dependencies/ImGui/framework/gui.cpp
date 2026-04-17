#include "headers/includes.h"
#include "headers/functions.h"
#include "headers/widgets.h"
#include "headers/config.h"
#include "../../../../Main/Cheat.hpp"

bool Initialized;

void c_gui::watermarks()
{
}

void c_gui::render()
{
    if (!Initialized) {
        gui->initialize();
        Initialized = true;
    }

	gui->set_next_window_size(SCALE(var->window.size));
	gui->begin("menu", nullptr, var->window.flags);
	{
		gui->set_style();
		gui->draw_decorations();

		{
			gui->begin_content("sections", SCALE(var->gui.sidebar_width, 0), SCALE(elements->section.padding), SCALE(elements->section.spacing));
			{
				gui->set_pos(SCALE(var->gui.logo_height), pos_y);
				int index = 0;
				int total_sections = var->gui.sections_data.second.size();
				float available_height = gui->window_height() - SCALE(var->gui.logo_height);
				float section_height = available_height / total_sections;
				
				for (const auto& section : var->gui.sections_data.second)
				{
					gui->set_pos(SCALE(var->gui.logo_height) + (index * section_height), pos_y);
					widgets->section(section, index, (int&)var->gui.sections_data.first);
					index++;
				}

				gui->easing(var->gui.section_alpha, var->gui.active_section == var->gui.sections_data.first ? 1.f : 0.f, 8.f, static_easing);

				if (var->gui.section_alpha == 0.f)
					var->gui.active_section = var->gui.sections_data.first;
			}
			gui->end_content();

			gui->sameline();
		}

		{
			gui->set_pos(SCALE(var->gui.padding), pos_y);
			gui->begin_group();

			gui->begin_content("topbar", ImVec2(gui->content_avail().x - SCALE(var->gui.padding), SCALE(var->gui.topbar_height) + 1), SCALE(elements->content.padding), SCALE(elements->content.spacing));
			{
				const char* title_text = (std::stringstream{} << var->gui.section_name.at((int)var->gui.active_section).data() << " / ").str().data();
				draw->text_clipped(gui->window_drawlist(), font->get(inter_semibold_data, 13), gui->window_pos() + SCALE(elements->content.padding.x, 0), gui->window_pos() + gui->window_size(), draw->get_clr(clr->widgets.text, var->gui.section_alpha), title_text, NULL, NULL, ImVec2(0.f, 0.3f));
				draw->text_clipped(gui->window_drawlist(), font->get(inter_semibold_data, 13), gui->window_pos() + ImVec2(SCALE(elements->content.padding.x) + gui->text_size(font->get(inter_semibold_data, 13), title_text).x, 0), gui->window_pos() + gui->window_size(), draw->get_clr(clr->widgets.text, var->gui.section_alpha * var->gui.sub_section_alpha), var->gui.sub_section_name.at((int)var->gui.active_section).at(var->gui.active_sub_section.at((int)var->gui.active_section)).data(), NULL, NULL, ImVec2(0.f, 0.3f));
				draw->text_clipped(gui->window_drawlist(), font->get(inter_semibold_data, 13), gui->window_pos() + SCALE(elements->content.padding.x, 0), gui->window_pos() + gui->window_size(), draw->get_clr(clr->widgets.text_inactive, var->gui.section_alpha), var->gui.section_desc.at((int)var->gui.active_section).data(), NULL, NULL, ImVec2(0.f, 0.7f));

				gui->set_pos(gui->window_width() - SCALE(180 + elements->content.padding.x), pos_x);
				widgets->sub_dropdown("subtabs", &var->gui.sub_section_data.at((int)var->gui.active_section), var->gui.sub_section_name.at((int)var->gui.active_section));

				gui->easing(var->gui.sub_section_alpha, var->gui.active_sub_section.at((int)var->gui.active_section) == var->gui.sub_section_data.at((int)var->gui.active_section) ? 1.f : 0.f, 8.f, static_easing);

				if (var->gui.sub_section_alpha == 0.f)
					var->gui.active_sub_section.at((int)var->gui.active_section) = var->gui.sub_section_data.at((int)var->gui.active_section);
			}
			gui->end_content();
		}

		{
			gui->push_var(style_var_alpha, var->gui.section_alpha * var->gui.sub_section_alpha);
			gui->begin_content("content", gui->content_avail() - SCALE(var->gui.padding, var->gui.padding) - ImVec2(0, 1), (var->gui.active_section == section_id::settings && var->gui.active_sub_section.at((int)var->gui.active_section) == 1) ? SCALE(0, 0) : SCALE(elements->content.padding), SCALE(elements->content.spacing));
			{
				if (var->gui.active_section == section_id::aimbot)
				{
                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 0)
                    {
                        gui->begin_group();
                        {
                            widgets->begin_child("General");
                            {
                                widgets->checkbox("Enable Silent");
                                widgets->slider_int("Silent Distance");
                                widgets->color_checkbox("Show Silent FOV");
                                widgets->slider_int("Silent FOV");
                                widgets->multi_dropdown("Silent Bone selection");
                            }
                            widgets->end_child();

                            widgets->begin_child("Extra");
                            {
                                widgets->checkbox("Enable Magic");
                                widgets->slider_int("Silent Thread Delay");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Miscellaneous");
                            {
                                widgets->checkbox("Silent Dynamic FOV");
                                widgets->slider_float("Miss Chance");
                                widgets->checkbox("Silent Ignore Dead");
                                widgets->checkbox("Silent Ignore Invisible");
                                widgets->checkbox("Silent Ignore Friends");
                                
                                widgets->color_checkbox("Show Silent Bone Line");
                                widgets->slider_float("Silent Bone Line Thickness");
                            }
                            widgets->end_child();

                        }
                        gui->end_group();
                    }

                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 1)
                    {
                        gui->begin_group();
                        {
                            widgets->begin_child("General");
                            {
                                widgets->checkbox("Enable Aimbot");
                                widgets->slider_int("Aimbot Distance");
                                widgets->color_checkbox("Show Aimbot FOV");
                                widgets->slider_int("Aimbot FOV");
                                widgets->multi_dropdown("Aimbot Bone selection");
                            }
                            widgets->end_child();

                            widgets->begin_child("Extra");
                            {
                                widgets->slider_int("Aimbot Thread Delay");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Miscellaneous");
                            {
                                widgets->slider_int("Aimbot Smoothness");
                                widgets->checkbox("Aimbot Ignore Dead");
                                widgets->checkbox("Aimbot Ignore Invisible");
                                widgets->checkbox("Aimbot Ignore Friends");
                                
                                widgets->color_checkbox("Show Aimbot Bone Line");
                                widgets->slider_float("Aimbot Bone Line Thickness");
                            }
                            widgets->end_child();

                        }
                        gui->end_group();
                    }

                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 2)
                    {
                        gui->begin_group();
                        {
                            widgets->begin_child("General");
                            {
                                widgets->checkbox("Enable Triggerbot");
                                widgets->key_select("Triggerbot Key", &cfg->get<checkbox_t>("Triggerbot Key").state.key);
                                widgets->slider_int("Triggerbot Distance");
                                widgets->color_checkbox("Show Triggerbot FOV");
                                widgets->slider_int("Triggerbot FOV");
                                widgets->multi_dropdown("Triggerbot Bone selection");
                            }
                            widgets->end_child();

                            widgets->begin_child("Triggerbot");
                            {
                                widgets->slider_int("Triggerbot Thread Delay");
                                widgets->slider_int("Triggerbot Delay");
                                widgets->slider_float("Crosshair Tolerance");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Miscellaneous");
                            {
                                widgets->checkbox("Triggerbot Ignore Dead");
                                widgets->checkbox("Triggerbot Ignore Invisible");
                                widgets->checkbox("Triggerbot Ignore Friends");
                                widgets->checkbox("Triggerbot Ignore NPC");
                                widgets->checkbox("Triggerbot Only Visible");
                                
                                widgets->color_checkbox("Show Triggerbot Bone Line");
                                widgets->slider_float("Triggerbot Bone Line Thickness");
                            }
                            widgets->end_child();

                        }
                        gui->end_group();
                    }
				}

				if (var->gui.active_section == section_id::misc)
                {
                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 0)
                    {
                        gui->begin_group();
                        {
                            widgets->begin_child("Godmode Settings");
                            {
                                widgets->checkbox("Enable Player Options");
                                widgets->checkbox("Enable God Mode");
                                widgets->checkbox("Enable Semi Godmode");
                            }
                            widgets->end_child();

                            widgets->begin_child("Health Armor Settings");
                            {
                                widgets->checkbox("Set Health");
                                if (cfg->get<checkbox_t>("Set Health").callback)
                                {
                                    widgets->slider_float("Health Amount");
                                }
                                widgets->checkbox("Set Armor");
                                if (cfg->get<checkbox_t>("Set Armor").callback)
                                {
                                    widgets->slider_float("Armor Amount");
                                }
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Player Settings");
                            {
                                widgets->checkbox("Enable Cam Fov");
                                if (cfg->get<checkbox_t>("Enable Cam Fov").callback)
                                {
                                    widgets->slider_float("Cam Fov Amount");
                                }
                                widgets->checkbox("Enable No Collision");
                                widgets->checkbox("Enable Absorption");
                                if (cfg->get<checkbox_t>("Enable Absorption").callback)
                                {
                                    widgets->slider_float("Absorption Percent");
                                }
                            }
                            widgets->end_child();

                        }
                        gui->end_group();

                    }

                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 1)
                    {
                        gui->begin_group();
                        {
                            widgets->begin_child("Vehicle");
                            {
                                widgets->checkbox("Enable Vehicle Options");
                                widgets->checkbox("Enable Vehicle Speed");
                                if (cfg->get<checkbox_t>("Enable Vehicle Speed").callback)
                                {
                                    widgets->slider_float("Vehicle Speed Amount");
                                }
                                widgets->checkbox("Enable Vehicle Fix");
                                
                                widgets->checkbox("Enable Vehicle Color");
                                if (cfg->get<checkbox_t>("Enable Vehicle Color").callback)
                                {
                                    widgets->checkbox("Enable Primary Color");
                                    if (cfg->get<checkbox_t>("Enable Primary Color").callback)
                                    {
                                        widgets->slider_int("Primary Color R");
                                        widgets->slider_int("Primary Color G");
                                        widgets->slider_int("Primary Color B");
                                    }
                                    
                                    widgets->checkbox("Enable Secondary Color");
                                    if (cfg->get<checkbox_t>("Enable Secondary Color").callback)
                                    {
                                        widgets->slider_int("Secondary Color R");
                                        widgets->slider_int("Secondary Color G");
                                        widgets->slider_int("Secondary Color B");
                                    }
                                }
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Vehicle Protection");
                            {
                                widgets->checkbox("Enable Vehicle Godmode");
                                widgets->checkbox("Enable Engine Fix");
                                widgets->checkbox("Enable Petrol Tank Fix");
                                widgets->checkbox("Enable Oil Tank Fix");
                                widgets->checkbox("Enable Water Tank Fix");
                                widgets->checkbox("Enable Never Explode");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();
                    }

                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 2)
                    {
                        gui->begin_group();
                        {
                            widgets->begin_child("Gun Settings");
                            {
                                widgets->checkbox("Enable Weapon Options");
                                widgets->checkbox("Enable Infinite Ammo");
                                widgets->checkbox("Enable No Recoil");
                                if (cfg->get<checkbox_t>("Enable No Recoil").callback)
                                {
                                    widgets->slider_float("No Recoil Value");
                                }
                                widgets->checkbox("Enable No Reload");
                                widgets->checkbox("Enable No Spread");
                                if (cfg->get<checkbox_t>("Enable No Spread").callback)
                                {
                                    widgets->slider_float("No Spread Value");
                                }
                                widgets->checkbox("Enable Range Modify");
                                if (cfg->get<checkbox_t>("Enable Range Modify").callback)
                                {
                                    widgets->slider_float("Range Modify Value");
                                }
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Damage Boost Settings");
                            {
                                widgets->checkbox("Enable Damage Boost");
                                if (cfg->get<checkbox_t>("Enable Damage Boost").callback)
                                {
                                    widgets->slider_float("Damage Boost Value");
                                }
                                widgets->checkbox("Enable Safe Damage Boost");
                                if (cfg->get<checkbox_t>("Enable Safe Damage Boost").callback)
                                {
                                    widgets->slider_float("Safe Damage Boost Value");
                                }
                            }
                            widgets->end_child();
                        }
                        gui->end_group();
                    }

                }

				if (var->gui.active_section == section_id::visuals)
				{
                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 0)
					{
                        gui->begin_group();
                        {
                            widgets->begin_child("ESP Settings");
                            {
                                widgets->checkbox("Enable ESP");
                                widgets->slider_int("ESP Distance");
                                widgets->checkbox("ESP Show Local Player");
                                widgets->checkbox("ESP Ignore Invisible");
                                widgets->checkbox("ESP Ignore Dead");
                                widgets->checkbox("ESP Ignore Friends");
                                widgets->checkbox("ESP Ignore NPC");
                            }
                            widgets->end_child();

                            widgets->begin_child("Text ESP");
                            {
                                widgets->color_checkbox("Enable Name ESP");
                                if (cfg->get<color_checkbox_t>("Enable Name ESP").callback)
                                {
                                    widgets->dropdown("Name Placement");
                                }

                                widgets->color_checkbox("Enable ID ESP");
                                if (cfg->get<color_checkbox_t>("Enable ID ESP").callback)
                                {
                                    widgets->dropdown("ID Placement");
                                }

                                widgets->color_checkbox("Enable Distance ESP");
                                if (cfg->get<color_checkbox_t>("Enable Distance ESP").callback)
                                {
                                    widgets->dropdown("Distance Placement");
                                }

                                widgets->color_checkbox("Enable Weapon ESP");
                                if (cfg->get<color_checkbox_t>("Enable Weapon ESP").callback)
                                {
                                    widgets->dropdown("Weapon Placement");
                                }
                            }
                            widgets->end_child();

                            widgets->begin_child("Line ESP");
                            {
                                widgets->color_checkbox("Enable Line ESP");
                                if (cfg->get<color_checkbox_t>("Enable Line ESP").callback)
                                {
                                    widgets->slider_float("Line Thickness");
                                    widgets->dropdown("Line Placement");
                                }
                            }
                            widgets->end_child();

                            widgets->begin_child("Offscreen ESP");
                            {
                                widgets->color_checkbox("Enable Offscreen ESP");
                                if (cfg->get<color_checkbox_t>("Enable Offscreen ESP").callback)
                                {
                                    widgets->dropdown("Offscreen Movement Type");
                                    widgets->slider_float("Offscreen Size");
                                    widgets->slider_float("Offscreen Range");
                                    widgets->slider_float("Offscreen Center Threashold");
                                }
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {

                            widgets->begin_child("Box ESP");
                            {
                                widgets->color_checkbox("Enable Box ESP");
                                if (cfg->get<color_checkbox_t>("Enable Box ESP").callback) 
                                {
                                    widgets->slider_int("Box Size");
                                    widgets->dropdown("Box Line Type");
                                    widgets->slider_float("Box Line Thickness");
                                    widgets->dropdown("Box Type");
                                }
                            }
                            widgets->end_child();


                            widgets->begin_child("Skeleton ESP");
                            {
                                widgets->color_checkbox("Enable Skeleton ESP");
                                if (cfg->get<color_checkbox_t>("Enable Skeleton ESP").callback)
                                {
                                    widgets->dropdown("Skeleton Type");
                                    widgets->dropdown("Skeleton Line Type");
                                    widgets->slider_float("Skeleton Line Thickness");
                                }

                            }
                            widgets->end_child();


                            widgets->begin_child("Head ESP");
                            {
                                widgets->color_checkbox("Enable Head ESP");
                                if (cfg->get<color_checkbox_t>("Enable Head ESP").callback)
                                {
                                    widgets->slider_float("Head Size");
                                    widgets->slider_float("Head Line Thickness");
                                }
                            }   
                            widgets->end_child();

                            widgets->begin_child("Health Bar ESP");
                            {
                                widgets->color_checkbox("Enable Health Bar ESP");
                                if (cfg->get<color_checkbox_t>("Enable Health Bar ESP").callback)
                                {
                                    widgets->dropdown("Health Bar Placement");
                                    widgets->color_checkbox("Enable Health Text");
                                    if (cfg->get<color_checkbox_t>("Enable Health Text").callback)
                                    {
                                        widgets->dropdown("Health Text Placement");
                                    }
                                }
                            }
                            widgets->end_child();

                            widgets->begin_child("Armor Bar ESP");
                            {
                                widgets->color_checkbox("Enable Armor Bar ESP");
                                if (cfg->get<color_checkbox_t>("Enable Armor Bar ESP").callback)
                                {
                                    widgets->dropdown("Armor Bar Placement");
                                    widgets->color_checkbox("Enable Armor Text");
                                    if (cfg->get<color_checkbox_t>("Enable Armor Text").callback)
                                    {
                                        widgets->dropdown("Armor Text Placement");
                                    }
                                }
                            }
                            widgets->end_child();



                            widgets->begin_child("Tracer ESP");
                            {
                                widgets->color_checkbox("Enable Tracer ESP");
                                if (cfg->get<color_checkbox_t>("Enable Tracer ESP").callback)
                                {
                                    widgets->slider_float("Tracer Duration");
                                    widgets->slider_float("Tracer Thickness");
                                }
                            }
                            widgets->end_child();
                        }
                        gui->end_group();
                    }

                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 1)
					{
                        gui->begin_group();
                        {
                            widgets->begin_child("Vehicle ESP");
                            {
                                widgets->checkbox("Enable Vehicle ESP");
                                widgets->color_checkbox("Vehicle ESP Marker");
                                widgets->color_checkbox("Vehicle ESP Health");
                                widgets->color_checkbox("Vehicle ESP Snapline");
                                widgets->dropdown("Vehicle ESP Snapline Placement");
                                widgets->color_checkbox("Vehicle ESP Distance");
                                widgets->color_checkbox("Vehicle ESP Name");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Vehicle Settings");
                            {
                                widgets->slider_int("Vehicle ESP Render Distance");
                                widgets->checkbox("Vehicle ESP Lock");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();
                    }

                    if (var->gui.active_sub_section.at((int)var->gui.active_section) == 2)  {
                        gui->begin_group();
                        {
                            widgets->begin_child("Radar");
                            {
                                widgets->checkbox("Enable Radar");
                                widgets->checkbox("Radar Show Players");
                                widgets->checkbox("Radar Show Vehicles");
                                widgets->checkbox("Radar Show Names");
                                widgets->checkbox("Radar Show Distance");
                                widgets->checkbox("Radar Show Direction");
                                widgets->checkbox("Radar Circle Style");
                                widgets->checkbox("Radar Show Waves");
                                widgets->checkbox("Radar Animate Waves");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();

                        gui->sameline();

                        gui->begin_group();
                        {
                            widgets->begin_child("Radar Settings");
                            {
                                widgets->slider_int("Radar Range");
                                widgets->slider_int("Radar Size");
                                widgets->dropdown("Radar Position");
                                widgets->color_checkbox("Radar Background Color");
                                widgets->color_checkbox("Radar Border Color");
                                widgets->color_checkbox("Radar Player Color");
                                widgets->color_checkbox("Radar Enemy Color");
                                widgets->color_checkbox("Radar Vehicle Color");
                                widgets->color_checkbox("Radar Friend Color");
                            }
                            widgets->end_child();
                        }
                        gui->end_group();
                    }
				}

				if (var->gui.active_section == section_id::playerlist)
				{
					static int selected_player = -1;
					
					gui->begin_group();
					{
						widgets->begin_child("Player List");
						{
							widgets->text_field("Player List Search");
							
							std::lock_guard<std::mutex> lock(Cheat::C_Five.GetLockLists());
							std::vector<Cheat::Entity>& PedList = Cheat::C_Five.GetEntitiyList();
							
							for (size_t i = 0; i < PedList.size(); i++) {
								Cheat::Entity& player = PedList[i];
								
								if (player.StaticInfo.bIsLocalPlayer)
									continue;
								
								if (player.Distance > Config.PlayerList.Options.ListDistance)
									continue;
								
								std::string player_name = player.StaticInfo.Name.empty() ? "Unknown" : player.StaticInfo.Name;
								
								std::string search_text = Config.PlayerList.Options.SearchText;
								if (!search_text.empty()) {
									std::string lower_player_name = player_name;
									std::string lower_search = search_text;
									std::transform(lower_player_name.begin(), lower_player_name.end(), lower_player_name.begin(), ::tolower);
									std::transform(lower_search.begin(), lower_search.end(), lower_search.begin(), ::tolower);
									
									if (lower_player_name.find(lower_search) == std::string::npos) {
										continue;
									}
								}
								
								std::string display_name = player_name;
								if (player.IsFriend) {
									display_name = "[F] " + display_name;
								}
								if (!player.Visible) {
									display_name = "[H] " + display_name;
								}
								
								std::string distance_text = " [" + std::to_string(player.Distance) + "m]";
								display_name += distance_text;
								
								if (widgets->selectable(display_name, selected_player == (int)i)->value_changed) {
									selected_player = (int)i;
								}
							}
						}
						widgets->end_child();
					}
					gui->end_group();
					
					gui->sameline();
					
					gui->begin_group();
					{
						widgets->begin_child("Player Info");
						{
							std::lock_guard<std::mutex> lock(Cheat::C_Five.GetLockLists());
							std::vector<Cheat::Entity>& PedList = Cheat::C_Five.GetEntitiyList();
							
							if (selected_player >= 0 && selected_player < (int)PedList.size()) {
								Cheat::Entity& player = Cheat::C_Five.GetEntitiyList()[selected_player];
								
								std::string player_name = player.StaticInfo.Name.empty() ? "Unknown" : player.StaticInfo.Name;
								ImGui::Text("Name: %s", player_name.c_str());
								ImGui::Text("Distance: %dm", player.Distance);
								
								if (player.Visible) {
									ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Visible: Yes");
								} else {
									ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Visible: No");
								}
								
								if (player.IsFriend) {
									ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 1.0f), "Friend: Yes");
								} else {
									ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), "Friend: No");
								}

								ImGui::Separator();
								
								ImGui::Text("Player ID: %d", player.StaticInfo.NetId);
								
								if (!player.SteamHex.empty() && player.SteamHex != "Unknown") {
									ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 1.0f), "Steam Hex: %s", player.SteamHex.c_str());
								} else {
									ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Steam Hex: Unknown");
								}
								
								if (!player.DiscordId.empty() && player.DiscordId != "Unknown") {
									ImGui::TextColored(ImVec4(0.5f, 0.8f, 1.0f, 1.0f), "Discord ID: %s", player.DiscordId.c_str());
								} else {
									ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Discord ID: Unknown");
								}
							} else {
								ImGui::Text("No player selected");
							}
						}
						widgets->end_child();
						
						widgets->begin_child("Actions");
						{
							std::lock_guard<std::mutex> lock(Cheat::C_Five.GetLockLists());
							std::vector<Cheat::Entity>& PedList = Cheat::C_Five.GetEntitiyList();
							
							if (selected_player >= 0 && selected_player < (int)PedList.size()) {
								Cheat::Entity& player = Cheat::C_Five.GetEntitiyList()[selected_player];
								
								if (widgets->button("Teleport To")->value_changed) {
									Cheat::LocalPEDInfo localPlayer = Cheat::C_Five.GetLocalPlayerInfo();
									Vector3D targetPosition = player.Cordinates;
									
									Cheat::C_Five.TeleportFunc(
										reinterpret_cast<uintptr_t>(localPlayer.Ped),
										localPlayer.Ped->GetNavigation(),
										localPlayer.Ped->GetModelInfo(),
										targetPosition,
										targetPosition,
										true
									);
								}
								
								if (widgets->button("Copy Clothes")->value_changed) {
									if (player.StaticInfo.Ped) {
										Cheat::Player::copyclothes(player.StaticInfo.Ped);
									}
								}
								
								if (player.IsFriend) {
									if (widgets->button("Remove Friend")->value_changed) {
										Cheat::C_Five.NetIdFriendList.erase(player.StaticInfo.NetId);
										player.IsFriend = false;
									}
								} else {
									if (widgets->button("Add Friend")->value_changed) {
										Cheat::C_Five.NetIdFriendList[player.StaticInfo.NetId] = true;
										player.IsFriend = true;
									}
								}
							} else {
								ImGui::Text("Select a player to see actions");
							}
						}
						widgets->end_child();
						
						widgets->begin_child("Player List Settings");
						{
							widgets->slider_int("Player List Distance");
						}
						widgets->end_child();
					}
					gui->end_group();
				}

				if (var->gui.active_section == section_id::vehiclelist)
				{
					static int selected_vehicle = -1;
					
					gui->begin_group();
					{
						widgets->begin_child("Vehicle List");
						{
							widgets->text_field("Vehicle List Search");
							
							std::lock_guard<std::mutex> lock(Cheat::C_Five.GetLockLists2());
							std::vector<Cheat::VehicleInfo>& VehicleList = Cheat::C_Five.GetVehicleLists();
							
							for (size_t i = 0; i < VehicleList.size(); i++) {
								Cheat::VehicleInfo& vehicle = VehicleList[i];
								
								if (vehicle.Distance > Config.VehicleList.Options.ListDistance)
									continue;
								
								std::string vehicle_name = vehicle.Name.empty() ? "Unknown Vehicle" : vehicle.Name;
								
								std::string search_text = Config.VehicleList.Options.SearchText;
								if (!search_text.empty()) {
									std::string lower_vehicle_name = vehicle_name;
									std::string lower_search = search_text;
									std::transform(lower_vehicle_name.begin(), lower_vehicle_name.end(), lower_vehicle_name.begin(), ::tolower);
									std::transform(lower_search.begin(), lower_search.end(), lower_search.begin(), ::tolower);
									
									if (lower_vehicle_name.find(lower_search) == std::string::npos) {
										continue;
									}
								}
								
								std::string display_name = vehicle_name;
								if (vehicle.LockState) {
									display_name = "[LOCKED] " + display_name;
								}
							if (vehicle.Driver) {
								display_name = "[OCCUPIED] " + display_name;
							}
								
								std::string distance_text = " [" + std::to_string(vehicle.Distance) + "m]";
								display_name += distance_text;
								
								if (widgets->selectable(display_name, selected_vehicle == (int)i)->value_changed) {
									selected_vehicle = (int)i;
								}
							}
						}
						widgets->end_child();
					}
					gui->end_group();
					
					gui->sameline();
					
					gui->begin_group();
					{
						widgets->begin_child("Vehicle Info");
						{
							std::lock_guard<std::mutex> lock(Cheat::C_Five.GetLockLists2());
							std::vector<Cheat::VehicleInfo>& VehicleList = Cheat::C_Five.GetVehicleLists();
							
							if (selected_vehicle >= 0 && selected_vehicle < (int)VehicleList.size()) {
								Cheat::VehicleInfo& vehicle = Cheat::C_Five.GetVehicleLists()[selected_vehicle];
								
								std::string vehicle_name = vehicle.Name.empty() ? "Unknown Vehicle" : vehicle.Name;
								ImGui::Text("Name: %s", vehicle_name.c_str());
								ImGui::Text("Distance: %dm", vehicle.Distance);
								
								if (vehicle.LockState) {
									ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Locked: Yes");
								} else {
									ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Locked: No");
								}
								
							} else {
								ImGui::Text("No vehicle selected");
							}
						}
						widgets->end_child();
						
						widgets->begin_child("Actions");
						{
							std::lock_guard<std::mutex> lock(Cheat::C_Five.GetLockLists2());
							std::vector<Cheat::VehicleInfo>& VehicleList = Cheat::C_Five.GetVehicleLists();
							
							if (selected_vehicle >= 0 && selected_vehicle < (int)VehicleList.size()) {
								Cheat::VehicleInfo& vehicle = Cheat::C_Five.GetVehicleLists()[selected_vehicle];
								
								if (widgets->button("Teleport To")->value_changed) {
									Cheat::LocalPEDInfo localPlayer = Cheat::C_Five.GetLocalPlayerInfo();
									Vector3D targetPosition = vehicle.Cordinates;
									
									Cheat::C_Five.TeleportFunc(
										reinterpret_cast<uintptr_t>(localPlayer.Ped),
										localPlayer.Ped->GetNavigation(),
										localPlayer.Ped->GetModelInfo(),
										targetPosition,
										targetPosition,
										true
									);
								}
								
							if (vehicle.LockState) {
								if (widgets->button("Unlock")->value_changed) {
									vehicle.Vehicle->SetDoorLock(CARLOCK_UNLOCKED);
								}
							} else {
								if (widgets->button("Lock")->value_changed) {
									vehicle.Vehicle->SetDoorLock(CARLOCK_LOCKED);
								}
							}
								
							} else {
								ImGui::Text("Select a vehicle to see actions");
							}
						}
						widgets->end_child();
						
						widgets->begin_child("Vehicle ESP Distance Settings");
						{
							widgets->slider_int("Vehicle List Distance");
						}
						widgets->end_child();
					}
					gui->end_group();
				}


				if (var->gui.active_section == section_id::world)
				{
					if (var->gui.active_sub_section.at((int)var->gui.active_section) == 0)
					{
						Cheat::Player::MapTeleport();
					}
					else if (var->gui.active_sub_section.at((int)var->gui.active_section) == 1)
					{
						Cheat::Player::Locations();
					}
				}


				if (var->gui.active_section == section_id::settings)
				{
					if (var->gui.active_sub_section.at((int)var->gui.active_section) == 0)
					{
						gui->begin_group();
						{
							widgets->begin_child("GUI");
							{
								widgets->color_checkbox("Accent gui color");
								if (cfg->get<color_checkbox_t>("Accent gui color").callback)
								{
									clr->accent.Value.x = cfg->get<color_checkbox_t>("Accent gui color").color[0];
									clr->accent.Value.y = cfg->get<color_checkbox_t>("Accent gui color").color[1];
									clr->accent.Value.z = cfg->get<color_checkbox_t>("Accent gui color").color[2];
								}
								else
									clr->accent.Value = ImVec4{ 1.f, 0.37f, 0.38f, 1.f };


								widgets->checkbox("Using animations");
								var->gui.use_animations = cfg->get<checkbox_t>("Using animations").callback;

								widgets->slider_float("Animation speed");
								var->gui.anim_speed = cfg->get<slider_float_t>("Animation speed").callback;

								if (widgets->button(xXorStr("Safe Unhook").c_str())->value_changed)
								{
									exit(1);
								}
							}
							widgets->end_child();
						}
						gui->end_group();

						gui->sameline();

						gui->begin_group();
						{
							widgets->begin_child("HUD");
							{
								widgets->checkbox("Spectator list");
								widgets->checkbox("Notifications");
							}
							widgets->end_child();

						}
						gui->end_group();

					}

					if (var->gui.active_sub_section.at((int)var->gui.active_section) == 1)
					{
						gui->push_var(style_var_item_spacing, SCALE(0, 0));

						draw->line(gui->window_drawlist(), gui->window_pos() + ImVec2(0, SCALE(elements->config.title_height) - 1), gui->window_pos() + ImVec2(gui->window_width(), SCALE(elements->config.title_height) - 1), draw->get_clr(clr->window.stroke));

						gui->begin_content("configs_title", SCALE(0, elements->config.title_height), SCALE(elements->content.padding), SCALE(elements->content.spacing), window_flags_no_move);
						{
							static int index = 0;
							static char buf[128];

							widgets->config_field("Create a config", buf, sizeof buf);

							gui->sameline();

							gui->set_pos(gui->window_width() - SCALE(elements->config.create_button + elements->content.padding.x), pos_x);
							if (widgets->create_button("J").value_changed && strlen(buf) > 0)
							{
								bool name_exists = false;
								for (const auto& config : var->gui.configs)
								{
									if (config.name == buf)
									{
										name_exists = true;
										break;
									}
								}

								if (!name_exists)
								{
									var->gui.configs.insert(var->gui.configs.begin(), { buf, "Creation date: 01.01.2025", index });
									index++;
									memset(buf, 0, sizeof buf);
								}
							}
						}
						gui->end_content();

						gui->begin_content("configs_list", SCALE(0, 0), SCALE(elements->content.padding), SCALE(elements->content.spacing), window_flags_no_move);
						{
							static int selected;

							gui->push_font(font->get(inter_medium_data, 15));
							for (int i = 0; i < var->gui.configs.size(); ++i)
								widgets->config(var->gui.configs.at(i).name, var->gui.configs.at(i).date, var->gui.configs.at(i).index, selected, i);
							gui->pop_font();
						}
						gui->end_content();
						gui->pop_var();
					}

				}
			}
			gui->end_content();
			gui->pop_var();

			gui->end_group();
		}

		gui->background_dimming();
	}
	gui->end();
}