// Rutinas del juego portadas desde el 68k. Cada función lleva la dirección original.
#ifndef JUEGO_H
#define JUEGO_H
#include <stdint.h>

// Variables del juego
#define PANTALLA_VISIBLE 0x1C48u   // long: buffer que muestra la copper
#define PANTALLA_DIBUJO  0x1C4Cu   // long: buffer donde se dibuja
#define CONTROL_ELEGIDO  0x7C73Au  // word: 0 = ratón, 0xFFFF = joystick

int  f_7582_bytekiller(uint32_t a0_datos, uint32_t a1_destino);  // 0 = ok, -1 = checksum mal
void f_9830_poner_pantalla(uint32_t d0_pantalla);
void f_325e_cambiar_pantalla(void);
void f_9ace_copiar_pantalla(uint32_t a0_origen, uint32_t a1_destino);
void f_99ec_puntero_sprite0(void);
void f_9b04_descomprimir_imagen(uint32_t a0_datos);
void f_a50e_guardar_fondo(uint32_t a1_pantalla, uint32_t a2_buffer, uint16_t d2_size, uint16_t d4_mod);
void f_a39c_dibujar_bob(uint16_t d0_x, uint16_t d1_y, uint16_t d2_size, uint32_t a0_datos, uint32_t a2_buffer);
void f_733e_dibujar_bobs(uint32_t a6_tabla);
void f_a1e6_fundido(uint32_t a0_origen, uint32_t a1_destino, uint16_t d7_colores, uint32_t a2_copper);
void f_3280_creditos(void);

// Puntero, entradas e interrupción de frame
void f_9880_puntero_normal(void);
void f_98c4_puntero_grande(void);
void f_992e_mover_puntero(void);
void f_997c_mover_puntero_grande(void);
void f_a91a_leer_raton(void);
void f_a9ee_leer_joystick(void);
void f_ac68_interrupcion(void);          // se engancha en amiga_interrupcion
void f_86fe_puntero_a_primera_zona(void);
void f_9a2e_activar_puntero(void);
void f_9a0c_preparar_puntero(void);

// Animaciones de bobs
void f_7320_reiniciar_animaciones(uint32_t a0_tabla);
void f_a586_restaurar_fondo(uint16_t d0_x, uint16_t d1_y, uint16_t d2_size, uint32_t a0_buffer);
void f_336a_animaciones(void);

// Menú principal y bucle
void f_72e4_fundido_salida(void);
void f_7302_fundido_entrada(void);
void f_7400_numero_texto(uint32_t a0, uint16_t valor, uint16_t cifras);   // número de 'cifras' dígitos + 0xFF
void f_7458_quitar_ceros(uint32_t a0, int16_t cifras);
void f_9a9c_borrar_pantalla(uint32_t a0);
void f_34d2_menu_principal(void);
void f_348c_comprobar_zonas(void);
void f_31f2_bucle_menu(void);
void f_31c4_arranque(void);              // no vuelve

// Cuadro de diálogo
void f_97a6_clic(void);
void f_9b34_caja(uint16_t d0_x, uint16_t d1_y, uint16_t d2_ancho, uint16_t d3_alto,
                 uint8_t d4, uint8_t d5, uint8_t d6);
void f_9d78_quitar_caja(void);

// Pantalla de opciones (modos 0/1/2 en 0x7C7FE; 2 = jugar un partido)
void f_4b90_pantalla_opciones(void);
void f_353e_jugar_partido(void);
void f_4d58_cambiar_nivel(void);
void f_4ed8_opcion_izquierda(void);
void f_4f8c_opcion_arriba(void);
void f_4fd2_opcion_abajo(void);
void f_4328_reiniciar_y_menu(void);
void f_354c_caja_jugar(void);
void f_3590_cerrar_caja(void);
void f_35b6_jugar(int segundo_boton);

// Utilidades
uint32_t f_747e_aleatorio(void);
uint32_t f_3cfc_generar_jugadores(uint32_t a0, uint32_t a1);   // devuelve A0 avanzado
void f_94d6_texto8(uint32_t a5, uint16_t x, uint16_t y, uint8_t color);
void f_95a2_texto16(uint32_t a5, uint16_t x, uint16_t y, uint8_t color);
uint16_t f_9daa_editar_texto(uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3, uint32_t a0);   // devuelve las letras escritas

// Modo liga (0x7C7FE: 0 = opción central del menú, 1 = entrenador)
void f_38aa_seleccion_equipos(void);
void f_3974_quitar_equipo(void);
void f_39a6_elegir_hueco(int16_t d7);
void f_39fa_elegir_equipo(int16_t d7);
void f_3ad8_volver_al_mapa(void);
void f_3b0c_aceptar_equipo(void);
void f_3b6c_cambiar_nombre(void);
void f_3bdc_empezar_liga(void);
void f_3da6_pantalla_liga(void);
void f_42d8_cerrar_caja_liga(void);
void f_428c_salir(void);
void f_43e4_duracion(void);
void f_4470_elegir_duracion(uint8_t opcion);
void f_501a_seleccionar_partido(void);
void f_5500_jugar_partido_liga(int16_t d7);
void f_4a86_disco_liga(void);
void f_4aec_cerrar_disco(void);
void f_7360_animar_disquete(uint16_t x, uint16_t y);
void f_459c_estadisticas(void);
void f_45ca_pagina_grupos(void);
void f_464c_grupo_siguiente(void);
void f_4668_grupo_anterior(void);
void f_47b6_pagina_equipos(void);
void f_48a6_equipo_anterior(void);
void f_4864_equipo_siguiente(void);
void f_48e6_marcar_equipo(void);

// Antes del partido (modo liga)
void f_561e_menu_previo(void);
void f_5c6e_cerrar_caja_previo(void);
void f_56c2_alineacion(void);
void f_574e_asignar_puesto(void);
void f_57bc_jugador_siguiente(void);
void f_57ee_elegir_jugador(int16_t d7);
void f_5818_puesto_siguiente(void);
void f_5836_elegir_puesto(int16_t d7);
void f_5890_pagina_info(void);
void f_58d4_volver_alineacion(void);
void f_58e6_entrenamiento(void);
void f_598a_tipo_entrenamiento(uint16_t tipo);
void f_5a42_entrenar(void);
void f_5f78_medico(void);
void f_609a_modo_medico(void);
void f_60c8_curar(void);
void f_5aa4_noche_libre(void);
void f_5cbe_elegir_noche(uint8_t n);
void f_5ddc_tacticas(void);
void f_5e96_elegir_tactica(uint8_t t);
void f_5f30_juego_duro(void);
void f_674c_jugar(void);

// Fin de jornada y siguientes rondas
void f_3e68_fin_de_jornada(void);
void f_3f70_siguiente_ronda(void);

#endif
