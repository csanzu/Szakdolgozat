# Szakdolgozat
IoT eszközök biztonságos távoli firmware-frissítési rendszerének fejlesztése
OTA firmware-disztribúció digitális aláírással, verzióellenőrzéssel, rollback lehetőséggel és eszközazonosítással.
```mermaid
gantt
    title OTA_firm_dist szakdolgozat_1
    dateFormat YYYY-MM-DD
    axisFormat %m.%d

    section Előkészületek
    Tájékozódás, tervezés   :done, a0, 2026-11-06,3d
    Hardver beszerzés      :done, a1, 2026-11-09, 4d
    ESP-IDF install, panel check  :done, a2, 2026-11-10, 3d
    GitHub rep, gitignore               :done, a3, 2026-11-13, 1d
    ESP-IDF projektváz (hello_world)        :done, a4, 2026-11-14, 2d

    section Backend
    Backend váz                             :active, b1, 2026-12-06, 2d
    Aláíró és kiadó script                  :b2, after b1, 2d

    section Eszközök
    OTA kliens (esp_https_ota)              :active, c1, 2026-12-06, 2d
    Első sikeres frissítés                  :milestone, m1, after c1, 0d
    Aláírás-ellenőrzés és rollback          :c2, after c1, 2d
    Rollback működik                        :milestone, m2, after c2, 0d

    section Tesztek
    Tesztkörnyezet (relé, analizátor)       :done, d1, 2026-11-19, 2d
    Biztonsági tesztek                      :d2, after c2, 3d
    Mérés és kiértékelés                    :d3, after d2, 2d

    section Dolgozat
    Tervezés, előkészítés                   :done, e1, 2026-11-07, 3d
    Irodalom, vázlat                        :active, e2, 2026-11-10, 27d
    Dolgozat írás                           :e3, 2026-12-07, 9d
    Átnézés                                 :e4, 2026-12-16, 1d
    Szakdolgozat 1 leadás                   :milestone, m3, 2026-12-17, 0d
```
A diagram a mermaid.live -val készült.
