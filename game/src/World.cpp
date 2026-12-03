std::vector<EntityHit> WorldDetectCollisions(const std::vector<Entity>& entities)
{
	std::vector<EntityHit> hits;
    for (size_t i = 0; i < entities.size(); i++)
    {
        for (size_t j = i + 1; j < entities.size(); j++)
        {
            const Entity& a = entities[i];
            const Entity& b = entities[j];

            if (EntityIsStatic(a) && EntityIsStatic(b)) continue;

            Vector2 mtv = Vector2Zeros;
            CollisionFunc func = COLLISION_TABLE[a.collider.type][b.collider.type];
            bool collision = func(a.pos, a.collider, b.pos, b.collider, &mtv);

            EntityHit hit{};
            if (collision)
            {
                // Ensure A is dynamic and B is static
                if (EntityIsStatic(a))
                {
                    hit.a = (Entity*)&b;
                    hit.b = (Entity*)&a;
                }
                else
                {
                    hit.a = (Entity*)&a;
                    hit.b = (Entity*)&b;
                }

                // We want our MTV to point FROM B TO A, so ensure that's the case:
                Vector2 ba = hit.a->pos - hit.b->pos;
                if (Vector2DotProduct(ba, mtv) < 0.0f)
                {
                    mtv *= -1.0f;
                }

                hit.mtv = mtv;
                hits.push_back(hit);
            }
        }
    }
	return hits;
}

void WorldResolveCollisions(std::vector<EntityHit> hits)
{
    for (EntityHit hit : hits)
    {
        // Insert Lab 8 code here
    }

    // Apply the MTV regardless of the physics-resolution to prevent tunnelling
    for (EntityHit hit : hits)
    {
        if (!EntityIsStatic(*hit.b))
        {
            // Resolve each entity 50% in opposite directions if they're both dynamic
            hit.a->pos += hit.mtv * 0.5f;
            hit.b->pos -= hit.mtv * 0.5f;
        }
        else
        {
            // Resolve A in 100% of the mtv since A is static and B is dynamic
            hit.a->pos += hit.mtv;
        }
    }

    for (EntityHit hit : hits)
    {
        if (hit.a->on_collision != nullptr)
        {
            hit.a->on_collision(hit.a, hit.b);
        }

        if (hit.b->on_collision != nullptr)
        {
            hit.b->on_collision(hit.b, hit.a);
        }
    }
}
