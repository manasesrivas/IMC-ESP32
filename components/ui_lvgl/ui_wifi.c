
#include "ui.h"

// lv_obj_t *ui_ScreenFimware = NULL;lv_obj_t *ui_ContainerConnectedWifi = NULL;lv_obj_t *ui_LabelNameWifiConnected = NULL;lv_obj_t *ui_ContainerListWifi = NULL;
// lv_obj_t * ui_list_wifi;
// event funtions

// build funtions

void ui_ScreenFimware_screen_init(void)
{
ui_ScreenFimware = lv_obj_create(NULL);
lv_obj_remove_flag( ui_ScreenFimware, LV_OBJ_FLAG_SCROLLABLE );    /// Flags

ui_ContainerConnectedWifi = lv_obj_create(ui_ScreenFimware);
lv_obj_remove_style_all(ui_ContainerConnectedWifi);
lv_obj_set_width( ui_ContainerConnectedWifi, 290);
lv_obj_set_height( ui_ContainerConnectedWifi, 60);
lv_obj_set_x( ui_ContainerConnectedWifi, 1 );
lv_obj_set_y( ui_ContainerConnectedWifi, -142 );
lv_obj_set_align( ui_ContainerConnectedWifi, LV_ALIGN_CENTER );
lv_obj_remove_flag( ui_ContainerConnectedWifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE );    /// Flags
lv_obj_set_style_radius(ui_ContainerConnectedWifi, 10, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_ContainerConnectedWifi, lv_color_hex(0x202C31), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_ContainerConnectedWifi, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_LabelNameWifiConnected = lv_label_create(ui_ScreenFimware);
lv_obj_set_width( ui_LabelNameWifiConnected, 257);
lv_obj_set_height( ui_LabelNameWifiConnected, LV_SIZE_CONTENT);   /// 1
lv_obj_set_x( ui_LabelNameWifiConnected, -35 );
lv_obj_set_y( ui_LabelNameWifiConnected, -140 );
lv_obj_set_align( ui_LabelNameWifiConnected, LV_ALIGN_RIGHT_MID );
lv_label_set_text(ui_LabelNameWifiConnected,"Sin Conexion");

ui_ContainerListWifi = lv_obj_create(ui_ScreenFimware);
lv_obj_remove_style_all(ui_ContainerListWifi);
lv_obj_set_width( ui_ContainerListWifi, 284);
lv_obj_set_height( ui_ContainerListWifi, 234);
lv_obj_set_x( ui_ContainerListWifi, 1 );
lv_obj_set_y( ui_ContainerListWifi, 102 );
lv_obj_set_align( ui_ContainerListWifi, LV_ALIGN_CENTER );
lv_obj_remove_flag( ui_ContainerListWifi, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE );    /// Flags
lv_obj_set_style_radius(ui_ContainerListWifi, 10, LV_PART_MAIN| LV_STATE_DEFAULT);
lv_obj_set_style_bg_color(ui_ContainerListWifi, lv_color_hex(0x202C31), LV_PART_MAIN | LV_STATE_DEFAULT );
lv_obj_set_style_bg_opa(ui_ContainerListWifi, 255, LV_PART_MAIN| LV_STATE_DEFAULT);

ui_list_wifi = lv_list_create(ui_ContainerListWifi);
lv_obj_set_size(ui_list_wifi, lv_pct(100), lv_pct(100));

}

void ui_ScreenFimware_screen_destroy(void)
{
   if (ui_ScreenFimware) lv_obj_del(ui_ScreenFimware);

// NULL screen variables
ui_ScreenFimware= NULL;
ui_ContainerConnectedWifi= NULL;
ui_LabelNameWifiConnected= NULL;
ui_ContainerListWifi= NULL;

}
