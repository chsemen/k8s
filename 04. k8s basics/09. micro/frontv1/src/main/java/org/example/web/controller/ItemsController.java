package org.example.web.controller;

import org.springframework.beans.factory.annotation.Value;
import org.springframework.core.ParameterizedTypeReference;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;
import org.springframework.web.client.RestClient;

import java.net.URI;
import java.util.List;

@RestController
@RequestMapping("/api/items")
public class ItemsController {
    private final RestClient rest;

    public ItemsController(
        RestClient.Builder builder,
        @Value("${app.backend.url}") URI backendUrl
    ) {
        this.rest = builder
                .baseUrl(backendUrl)
                .build();
    }

    @GetMapping
    public List<ItemDto> items() {
        return this.rest.get()
                .uri("/api/items")
                .retrieve()
                .body(new ParameterizedTypeReference<List<ItemDto>>() {});
    }

    public record ItemDto(long id, String name) {}
}
