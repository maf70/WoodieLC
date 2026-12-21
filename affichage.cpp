#if ARDUINO >= 100
#include "Arduino.h"
#else
extern "C" {
#include "WConstants.h"
}
#endif

#include <Wire.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "affichage.h"

void affiche_header(void){
  // Sonde en defaut (-127) : affiche ## au lieu de la valeur crue
  if (temperature_eau < -20) display.print(F("# "));
  else                       display.print(temperature_eau, DEC);
  display.print(F(" "));
  //display.println(temperature_K);
  display.print(optic_seconde, DEC);
  display.print(F(" "));
  display.print(blocage, DEC);
  display.print(F(" "));
  if (temperature_vis < -20) display.println(F("# "));
  else                       display.println(temperature_vis, DEC);
}

void affiche_reglage(const char * message, int valeur){
  display.print(message);
  display.println(": ");
  display.print(valeur);
}

void affiche_date(const u8 detail)
{
    long int uptime=millis()/1000 + millis_overflow * 4294967296;

    // up time since power on
  if ( uptime / 86400 >= 1 ) {
    display.print(uptime/86400);
    display.print("J ");
    if ( detail) {
      display.print(uptime%86400/3600);
      display.print("h ");
    }
  } else if ( uptime / 3600 >= 1 ) {
    display.print(uptime/3600);
    display.print("h ");
    if ( detail) {
      display.print((uptime%3600)/60);
      display.print("mn ");
    }
  } else if ( uptime / 60 >= 1 ) {
    display.print(uptime/60);
    display.print("mn ");
    if ( detail) {
      display.print(uptime%60);
      display.print("s ");
    }
  } else {
    display.print(uptime%60);
    display.print("s ");
  }
  display.print(millis_overflow);
  display.print(" ");
}

void affiche_boiler(const u8 etat, const u8 screen){
  switch ( etat) {
    case ETAT_REPOS:
      display.println("  REPOS");
    break;;
    case ETAT_FORCE_CHAUFFE:
      display.println("DEMARRAGE");
    break;;
    case ETAT_CHAUFFE:
      display.println(" CHAUFFE");
    break;;
    case ETAT_STOP:
      display.println("  STOP");
    break;;
    default:
      display.println("  UNDEF");
  }
  if (screen == BOILER_SCREEN_DEBUG ) display.setTextSize(1);      // 1:2 pixel scale
  display.print(tic, DEC);
  display.print(" ");
  display.print(nb_cycle, DEC);
  display.print(" ");
  if (screen == BOILER_SCREEN_DEBUG ) {
    display.println("");
    display.print(temperature_error_eau_total , DEC);
    display.print(" ");
    display.print(temperature_error_vis_total , DEC);
    display.print("  ");
    display.print(sonde_error_0_total , DEC);
    display.print(" ");
    display.print(sonde_error_1_total , DEC);
    display.print(" ");
    display.println(sonde_error_X_total , DEC);
  }
  else
  {
    display.println(temperature_error_eau_total + temperature_error_vis_total \
                  + sonde_error_0_total        \
                  + sonde_error_1_total + sonde_error_X_total, DEC);
  }
  if (screen == BOILER_SCREEN_DEBUG ) {
    display.print(stat_cycle_total, DEC);
    display.print(" ");
    display.print(stat_chauffe_total, DEC);
    display.print(" ");
  }
  display.print(stat_cycle, DEC);
  display.print(" ");
  display.println(stat_repos, DEC);
  if (screen == BOILER_SCREEN_DEBUG ) {
    display.print(VERSION_NB);
    display.print(" ");
    affiche_date(1);
  }

}

static void affiche_duree(unsigned long duree)
{
  unsigned long jours = duree / 86400;
  unsigned long heures = (duree % 86400) / 3600;
  unsigned long minutes = (duree % 3600) / 60;
  unsigned long secondes = duree % 60;

  if (jours > 0) {
    display.print(jours, DEC);
    display.print("J ");
    display.print(heures, DEC);
    display.print("h ");
  } else if (heures > 0) {
    display.print(heures, DEC);
    display.print("h ");
    display.print(minutes, DEC);
    display.print("mn ");
  } else if (minutes > 0) {
    display.print(minutes, DEC);
    display.print("mn ");
  } else {
    display.print(secondes, DEC);
    display.print("s");
  }
}

static void affiche_details_debug(void)
{
  display.print(temperature_error_eau_total, DEC);
  display.print(" ");
  display.print(temperature_error_vis_total, DEC);
  display.print(" ");
  display.print(sonde_error_0_total, DEC);
  display.print(" ");
  display.print(sonde_error_1_total, DEC);
  display.print(" ");
  display.println(sonde_error_X_total, DEC);
  display.print(stat_cycle_total, DEC);
  display.print(" ");
  display.print(stat_chauffe_total, DEC);
  display.print(" ");
  display.print(stat_cycle, DEC);
  display.print(" ");
  display.println(stat_repos, DEC);
  display.print(VERSION_NB);
  display.print(" ");
  affiche_duree(tic);
}

void affiche_secu(const u8 secu, const u8 screen){

  display.print("SECU: ");
  switch ( secu ) {
    case ERROR_TEMP_SECU:
      display.print("Te");
      break;
    case ERROR_TEMP_VIS:
      display.print("Tv");
      break;
    default:
      display.print("S?");
  }
  display.println();
  if (screen != BOILER_SCREEN_DEBUG) {
    display.print(temperature_eau, DEC);
    display.print(" ");
    display.print(temperature_vis, DEC);
    display.print(" ");
    display.print(temperature_error_eau_total + temperature_error_vis_total + sonde_error_0_total + sonde_error_1_total + sonde_error_X_total, DEC);
    display.println();
    affiche_duree(tic);
  } else {
    display.setTextSize(1);
    affiche_details_debug();
  }
}

void affiche_error(const u8 erreur, const u8 screen){

  display.print("ERR: ");
  switch ( erreur ) {
    case ERROR_1_PROBE:
      display.print("1T");
      break;
    case ERROR_0_PROBE:
      display.print("0T");
      break;
    case ERROR_X_PROBE:
      display.print("xT");
      break;
    case ERROR_VIS:
      display.print("M");
      break;
    case ERROR_TEMP_ERROR:
      display.print("Tr");
      break;
    default:
      display.print("E?");
  }
  display.println();
  if (screen != BOILER_SCREEN_DEBUG) {
    display.print(temperature_eau, DEC);
    display.print(" ");
    display.print(temperature_vis, DEC);
    display.print(" ");
    display.print(temperature_error_eau_total + temperature_error_vis_total + sonde_error_0_total + sonde_error_1_total + sonde_error_X_total, DEC);
    display.println();
    affiche_duree(tic);
  } else {
    display.setTextSize(1);
    affiche_details_debug();
  }
}


void affiche_version(void){
  display.println(" VERSION");
  display.println(VERSION_DATE);
  display.println(VERSION_NB);
}

void affiche_stop(void){
  display.println("  ARRET ");
  display.println("INV VENTIL");
  display.println("VIS  REGL.");
}

void affiche_stats(void){
  display.println("  STATS");
  affiche_date(1);
  display.println("");
  display.print(stat_cycle_total);
  display.print(" ");
  display.print(stat_chauffe_total);
}

void affiche_reglage(void){
    display.println(" REGLAGE");
}
