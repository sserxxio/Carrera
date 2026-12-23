#!/bin/sh
# Establecer variables: interfaces para la red interna y la red externa
# por ejemplo: enp0s3,…
export INTERNAL_NETWORK=enp0s3
export EXTERNAL_NETWORK=enp0s8
# Vaciar y reiniciar tablas
iptables -F
iptables -X
iptables -Z
iptables -t nat -F
# Establecer políticas por defecto (denegar por defecto: DROP)
iptables -P INPUT DROP # descartar entradas al firewall
iptables -P OUTPUT DROP # descartar salidas del firewall
iptables -P FORWARD DROP # descartar tráfico redirigido a través del firewall
iptables -t nat -P PREROUTING ACCEPT # aceptar traducción de direcciones
iptables -t nat -P POSTROUTING ACCEPT # en ambos sentidos
# Permitirle todo al localhost (firewall)
iptables -A INPUT -i lo -j ACCEPT
iptables -A OUTPUT -o lo -j ACCEPT

# SNAT (enmascaramiento de paquetes de la red interna (10.0.3.0/24) a
# la red externa
iptables -t nat -A POSTROUTING -s 10.0.3.0/24 \
-o $EXTERNAL_NETWORK -j MASQUERADE
# DNAT (servicio HTTP [puerto 80] redireccionado a la red interna)
iptables -t nat -A PREROUTING -i $EXTERNAL_NETWORK \
-p tcp --dport 80 -j DNAT \
--to-destination 10.0.3.40:80
# Habilitar redireccionamiento de paquetes
echo 1 > /proc/sys/net/ipv4/ip_forward

# Limitar tráfico ICMP (permitir como máximo 5 peticiones/segundo)
iptables -A INPUT -p icmp -m limit --limit 5/second -j ACCEPT
iptables -A OUTPUT -p icmp -m limit --limit 5/second -j ACCEPT
iptables -A FORWARD -p icmp -m limit --limit 5/second -j ACCEPT
# FILTRO DE ENTRADA PARA LA RED INTERNA
# Permitir redireccionamiento de servicios (peticiones + sus respuestas)
# [necesario porque usamos DROP por defecto]
iptables -A FORWARD -i $EXTERNAL_NETWORK -d 10.0.3.40 -p tcp --dport 80 \
-j ACCEPT
iptables -A FORWARD -i $INTERNAL_NETWORK -s 10.0.3.40 -p tcp --sport 80 \
-m state --state ESTABLISHED,RELATED -j ACCEPT
# Registrar (log) los accesos a la red interna
iptables -A FORWARD -i $EXTERNAL_NETWORK -d 10.0.3.0/24 -j LOG --log-prefix \ "Acceso a la RED INTERNA:"
# # FILTRO DE SALIDA PARA LA RED INTERNA
# Permitir conexiones HTTP salientes + sus respuestas
iptables -A FORWARD -i $INTERNAL_NETWORK -s 10.0.3.0/24 -p tcp --dport 80 \
-j ACCEPT
iptables -A FORWARD -o $INTERNAL_NETWORK -d 10.0.3.0/24 -p tcp --sport 80 \
-m state --state ESTABLISHED,RELATED -j ACCEPT
# Permitir peticiones DNS salientes + sus respuestas (TCP y UDP)
iptables -A FORWARD -i $INTERNAL_NETWORK -s 10.0.3.0/24 -p tcp --dport 53 \
-j ACCEPT
iptables -A FORWARD -o $INTERNAL_NETWORK -d 10.0.3.0/24 -p tcp --sport 53 \
-m state --state ESTABLISHED,RELATED -j ACCEPT
iptables -A FORWARD -i $INTERNAL_NETWORK -s 10.0.3.0/24 -p udp --dport 53 \
-j ACCEPT
iptables -A FORWARD -o $INTERNAL_NETWORK -d 10.0.3.0/24 -p udp --sport 53 \
-m state --state ESTABLISHED,RELATED -j ACCEPT

# Modificacion 2
# DNAT: redirigir finger entrante por la IP externa al host interno
iptables -t nat -A PREROUTING -i $EXTERNAL_NETWORK \
  -p tcp --dport 79 -j DNAT \
  --to-destination 10.0.3.40:79

# FORWARD: permitir finger de externo hacia interno (tras DNAT)
iptables -A FORWARD -i $EXTERNAL_NETWORK -d 10.0.3.40 \
  -p tcp --dport 79 -j ACCEPT

# FORWARD: permitir respuesta del interno hacia externo
iptables -A FORWARD -i $INTERNAL_NETWORK -s 10.0.3.40 \
  -p tcp --sport 79 -m state --state ESTABLISHED,RELATED -j ACCEPT

# FORWARD: permitir finger saliente desde la red interna hacia externo
iptables -A FORWARD -i $INTERNAL_NETWORK -s 10.0.3.0/24 \
  -p tcp --dport 79 -j ACCEPT

# FORWARD: permitir respuesta del externo hacia interno
iptables -A FORWARD -o $INTERNAL_NETWORK -d 10.0.3.0/24 \
  -p tcp --sport 79 -m state --state ESTABLISHED,RELATED -j ACCEPT
  
# Rechazar cualquier otro intento de salida (DROP por defecto) con REJECT
iptables -A FORWARD -i $INTERNAL_NETWORK -s 10.0.3.0/24 -j REJECT \
--reject-with icmp-port-unreachable
# FILTRADO DE CONEXIONES HACIA EL FIREWALL
# Permitir tráfico SSH de entrada y salida al firewall desde la red interna;
# el resto, bloqueado por la política por defecto

iptables -A INPUT -i $INTERNAL_NETWORK -s 10.0.3/24 -p tcp --dport 22 -j ACCEPT
iptables -A OUTPUT -o $INTERNAL_NETWORK -d 10.0.3/24 -p tcp --sport 22 \
-j ACCEPT
# Registrar (log) los intentos de acceso al firewall desde la red externa
iptables -A INPUT -i $EXTERNAL_NETWORK -j LOG --log-prefix \
"Acceso al FIREWALL:"

# Modificacion 1
# Permitir FTP desde la red externa al firewall (puerto 21)
iptables -A INPUT -i $EXTERNAL_NETWORK -p tcp --dport 21 -j ACCEPT

# Permitir respuestas del firewall hacia la red externa
iptables -A OUTPUT -o $EXTERNAL_NETWORK -p tcp --sport 21 \
-m state --state ESTABLISHED,RELATED -j ACCEPT

# Permitir conexiones relacionadas, por si acaso
iptables -A INPUT -m state --state ESTABLISHED,RELATED -j ACCEPT
iptables -A OUTPUT -m state --state ESTABLISHED,RELATED -j ACCEPT
