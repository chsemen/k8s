package org.example.web;

import lombok.extern.slf4j.Slf4j;
import org.springframework.boot.ApplicationRunner;
import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import org.springframework.context.ApplicationEvent;
import org.springframework.context.ApplicationListener;
import org.springframework.context.annotation.Bean;
import org.springframework.jdbc.core.simple.JdbcClient;

import java.time.Instant;

@Slf4j
@SpringBootApplication
public class WebApplication {

	public static void main(String[] args) {
		SpringApplication.run(WebApplication.class, args);
	}

    @Bean
    public ApplicationRunner runner(
            JdbcClient jdbcClient
    ) {
        return args -> {
            jdbcClient.sql("INSERT INTO items(name) VALUES(:name)")
                    .param("name", String.format("Job at %s", Instant.now()))
                    .update();
        };
    }

    /**
     *
     * {@link org.springframework.boot.context.event.ApplicationStartedEvent}
     * {@link org.springframework.boot.context.event.ApplicationReadyEvent}
     * {@link org.springframework.boot.SpringApplication#run(String...)}
     */
    @Bean
    public ApplicationListener<ApplicationEvent> applicationEventListener() {

        return event -> log.info("Event: {}", event.getClass().getSimpleName());
    }
}
